#include "runtime/cpu_context.hpp"
#include <algorithm>
#include <sstream>
#include <string>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace ps4::runtime {

thread_local uint64_t MemorySpace::active_guest_pc_ = 0;

MemorySpace::MemorySpace(size_t size_bytes, uint64_t base_vaddr)
    : base_vaddr_(base_vaddr), mem_(size_bytes, 0) {
    if (size_bytes > 0x200000) {
        dynamic_cursor_ = base_vaddr + size_bytes / 2;
        dynamic_end_ = base_vaddr + size_bytes - 0x100000;
    }
}

void MemorySpace::add_region(Region region) {
    if (region.start >= region.end || region.start < base_vaddr_ ||
        region.end - base_vaddr_ > mem_.size()) return;
    std::lock_guard<std::mutex> lock(regions_mutex_);
    regions_.push_back(region);
}

bool MemorySpace::query_region(uint64_t address, Region& region) const {
    std::lock_guard<std::mutex> lock(regions_mutex_);
    for (auto it = regions_.rbegin(); it != regions_.rend(); ++it) {
        if (address >= it->start && address < it->end) { region = *it; return true; }
    }
    for (auto it = sparse_regions_.rbegin(); it != sparse_regions_.rend(); ++it) {
        if (address >= it->start && address < it->end) { region = *it; return true; }
    }
    return false;
}

std::vector<MemorySpace::Region> MemorySpace::regions() const {
    std::lock_guard<std::mutex> lock(regions_mutex_);
    return regions_;
}

bool MemorySpace::map_sparse_region(uint64_t start, uint64_t size, uint32_t protection, uint64_t physical) {
    if (!size || start > UINT64_MAX - size) return false;
    const uint64_t end = start + size;
    std::lock_guard<std::mutex> lock(regions_mutex_);
    for (const auto& region : sparse_regions_) {
        if (start < region.end && region.start < end) {
            return region.start == start && region.end == end && region.offset == physical;
        }
    }
    sparse_regions_.push_back({start, end, physical, protection, 0, 0x13});
    return true;
}

namespace {
constexpr uint64_t kSparsePageSize = 4096;
}

static bool sparse_range_contains(const std::vector<MemorySpace::Region>& regions,
                                  uint64_t address, size_t len) {
    for (auto it = regions.rbegin(); it != regions.rend(); ++it) {
        if (address >= it->start && address < it->end &&
            static_cast<uint64_t>(len) <= it->end - address) return true;
    }
    return false;
}

static void sparse_read(std::mutex& mutex,
                        const std::vector<MemorySpace::Region>& regions,
                        const std::unordered_map<uint64_t, std::array<uint8_t, 4096>>& pages,
                        uint64_t address, void* dst, size_t len) {
    if (!sparse_range_contains(regions, address, len)) {
        throw std::out_of_range("Virtual address is not inside a sparse mapped region: " + std::to_string(address));
    }
    auto* out = static_cast<uint8_t*>(dst);
    std::lock_guard<std::mutex> lock(mutex);
    while (len) {
        const uint64_t page = address / kSparsePageSize;
        const size_t page_offset = static_cast<size_t>(address % kSparsePageSize);
        const size_t count = std::min(len, static_cast<size_t>(kSparsePageSize) - page_offset);
        const auto it = pages.find(page);
        if (it == pages.end()) std::memset(out, 0, count);
        else std::memcpy(out, it->second.data() + page_offset, count);
        address += count;
        out += count;
        len -= count;
    }
}

static void sparse_write(std::mutex& mutex,
                         const std::vector<MemorySpace::Region>& regions,
                         std::unordered_map<uint64_t, std::array<uint8_t, 4096>>& pages,
                         uint64_t address, const void* src, size_t len) {
    if (!sparse_range_contains(regions, address, len)) {
        throw std::out_of_range("Virtual address is not inside a sparse mapped region: " + std::to_string(address));
    }
    const auto* in = static_cast<const uint8_t*>(src);
    std::lock_guard<std::mutex> lock(mutex);
    while (len) {
        const uint64_t page = address / kSparsePageSize;
        const size_t page_offset = static_cast<size_t>(address % kSparsePageSize);
        const size_t count = std::min(len, static_cast<size_t>(kSparsePageSize) - page_offset);
        auto [it, inserted] = pages.try_emplace(page);
        if (inserted) it->second.fill(0);
        std::memcpy(it->second.data() + page_offset, in, count);
        address += count;
        in += count;
        len -= count;
    }
}

void MemorySpace::configure_dynamic_range(uint64_t begin, uint64_t end) {
    std::lock_guard<std::mutex> lock(regions_mutex_);
    dynamic_cursor_ = begin;
    dynamic_end_ = end;
}

uint64_t MemorySpace::map_dynamic(uint64_t size, uint64_t alignment, uint32_t protection, uint64_t physical) {
    if (!size || !alignment || (alignment & (alignment - 1))) return 0;
    std::lock_guard<std::mutex> lock(regions_mutex_);
    if (dynamic_cursor_ > UINT64_MAX - (alignment - 1)) return 0;
    const uint64_t start = (dynamic_cursor_ + alignment - 1) & ~(alignment - 1);
    if (start > dynamic_end_ || size > dynamic_end_ - start ||
        start < base_vaddr_ || start - base_vaddr_ > mem_.size() ||
        size > mem_.size() - (start - base_vaddr_)) return 0;
    dynamic_cursor_ = start + size;
    regions_.push_back({start, start + size, physical, protection, 0, 0x12});
    return start;
}

uint64_t MemorySpace::map_sparse_dynamic(uint64_t size, uint64_t alignment,
                                         uint32_t protection, uint64_t physical) {
    if (!size || !alignment || (alignment & (alignment - 1))) return 0;
    if (mem_.size() > UINT64_MAX - base_vaddr_) return 0;

    std::lock_guard<std::mutex> lock(regions_mutex_);
    uint64_t candidate = base_vaddr_ + static_cast<uint64_t>(mem_.size());
    for (;;) {
        if (candidate > UINT64_MAX - (alignment - 1)) return 0;
        const uint64_t start = (candidate + alignment - 1) & ~(alignment - 1);
        if (start > UINT64_MAX - size) return 0;
        const uint64_t end = start + size;

        uint64_t next = start;
        for (const auto& region : regions_) {
            if (start < region.end && region.start < end) next = std::max(next, region.end);
        }
        for (const auto& region : sparse_regions_) {
            if (start < region.end && region.start < end) next = std::max(next, region.end);
        }
        if (next == start) {
            sparse_regions_.push_back({start, end, physical, protection, 0, 0x13});
            return start;
        }
        candidate = next;
    }
}

size_t MemorySpace::translate(uint64_t vaddr, size_t len) const {
    if (vaddr < base_vaddr_) {
        throw std::out_of_range("Virtual address below mapped memory base: " + std::to_string(vaddr));
    }
    const uint64_t offset = vaddr - base_vaddr_;
    if (offset > mem_.size() || len > mem_.size() - static_cast<size_t>(offset)) {
        throw std::out_of_range("Virtual address exceeds mapped memory size: " + std::to_string(vaddr) +
                                " (base=" + std::to_string(base_vaddr_) +
                                ", size=" + std::to_string(mem_.size()) +
                                ", offset=" + std::to_string(offset) +
                                ", access_size=" + std::to_string(len) + ")");
    }
    return static_cast<size_t>(offset);
}

void MemorySpace::write_bytes(uint64_t vaddr, const void* src, size_t len) {
    if (len == 0) return;
    size_t off = 0;
    std::string sparse_failure;
    try {
        off = translate(vaddr, len);
    } catch (const std::out_of_range& error) {
        if (vaddr >= base_vaddr_ + mem_.size()) {
            try {
                sparse_write(sparse_mutex_, sparse_regions_, sparse_pages_, vaddr, src, len);
                return;
            } catch (const std::out_of_range& sparse_error) {
                sparse_failure = sparse_error.what();
            }
        }
        const auto caller = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
        uintptr_t caller_offset = caller;
#ifdef _WIN32
        caller_offset -= reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
#endif
        std::ostringstream message;
        message << error.what() << " (guest_pc=0x" << std::hex << current_guest_pc()
                << ", write caller=" << std::dec << caller_offset << ", size=" << len;
        if (!sparse_failure.empty()) message << ", sparse fallback: " << sparse_failure;
        message << ")";
        throw std::out_of_range(message.str());
    }
    std::memcpy(mem_.data() + off, src, len);
}

void MemorySpace::read_bytes(uint64_t vaddr, void* dst, size_t len) const {
    if (len == 0) return;
    size_t off = 0;
    try {
        off = translate(vaddr, len);
    } catch (const std::out_of_range& error) {
        if (vaddr >= base_vaddr_ + mem_.size()) {
            try {
                sparse_read(sparse_mutex_, sparse_regions_, sparse_pages_, vaddr, dst, len);
                return;
            } catch (const std::out_of_range&) {
            }
        }
        const auto caller = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
        uintptr_t caller_offset = caller;
#ifdef _WIN32
        caller_offset -= reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
#endif
        std::ostringstream message;
        message << error.what() << " (guest_pc=0x" << std::hex << current_guest_pc()
                << ", read caller=" << std::dec << caller_offset << ", size=" << len << ")";
        throw std::out_of_range(message.str());
    }
    std::memcpy(dst, mem_.data() + off, len);
}

void MemorySpace::fxsave(const CpuContext& ctx, uint64_t vaddr, bool wide) {
    if ((vaddr & 0x0FULL) != 0) throw std::runtime_error("FXSAVE destination is not 16-byte aligned");
    std::array<uint8_t, 512> image{};
    std::memcpy(image.data(), &ctx.x87_control_word, sizeof(ctx.x87_control_word));
    std::memcpy(image.data() + 2, &ctx.x87_status_word, sizeof(ctx.x87_status_word));
    image[4] = ctx.x87_tag_word;
    std::memcpy(image.data() + 6, &ctx.x87_opcode, sizeof(ctx.x87_opcode));
    if (wide) {
        std::memcpy(image.data() + 8, &ctx.x87_instruction_pointer, sizeof(ctx.x87_instruction_pointer));
        std::memcpy(image.data() + 16, &ctx.x87_data_pointer, sizeof(ctx.x87_data_pointer));
    } else {
        const uint32_t ip = static_cast<uint32_t>(ctx.x87_instruction_pointer);
        const uint32_t dp = static_cast<uint32_t>(ctx.x87_data_pointer);
        std::memcpy(image.data() + 8, &ip, sizeof(ip));
        std::memcpy(image.data() + 16, &dp, sizeof(dp));
    }
    std::memcpy(image.data() + 24, &ctx.mxcsr, sizeof(ctx.mxcsr));
    std::memcpy(image.data() + 28, &ctx.mxcsr_mask, sizeof(ctx.mxcsr_mask));
    for (size_t i = 0; i < ctx.x87_st.size(); ++i)
        std::memcpy(image.data() + 32 + i * 16, ctx.x87_st[i].data(), ctx.x87_st[i].size());
    for (size_t i = 0; i < 16; ++i)
        std::memcpy(image.data() + 160 + i * 16, ctx.xmm[i].u8, sizeof(ctx.xmm[i].u8));
    write_bytes(vaddr, image.data(), image.size());
}

void MemorySpace::fxrstor(CpuContext& ctx, uint64_t vaddr, bool wide) const {
    if ((vaddr & 0x0FULL) != 0) throw std::runtime_error("FXRSTOR source is not 16-byte aligned");
    std::array<uint8_t, 512> image{};
    read_bytes(vaddr, image.data(), image.size());
    std::memcpy(&ctx.x87_control_word, image.data(), sizeof(ctx.x87_control_word));
    std::memcpy(&ctx.x87_status_word, image.data() + 2, sizeof(ctx.x87_status_word));
    ctx.x87_tag_word = image[4];
    std::memcpy(&ctx.x87_opcode, image.data() + 6, sizeof(ctx.x87_opcode));
    if (wide) {
        std::memcpy(&ctx.x87_instruction_pointer, image.data() + 8, sizeof(ctx.x87_instruction_pointer));
        std::memcpy(&ctx.x87_data_pointer, image.data() + 16, sizeof(ctx.x87_data_pointer));
    } else {
        uint32_t ip = 0, dp = 0;
        std::memcpy(&ip, image.data() + 8, sizeof(ip));
        std::memcpy(&dp, image.data() + 16, sizeof(dp));
        ctx.x87_instruction_pointer = ip;
        ctx.x87_data_pointer = dp;
    }
    std::memcpy(&ctx.mxcsr, image.data() + 24, sizeof(ctx.mxcsr));
    std::memcpy(&ctx.mxcsr_mask, image.data() + 28, sizeof(ctx.mxcsr_mask));
    for (size_t i = 0; i < ctx.x87_st.size(); ++i)
        std::memcpy(ctx.x87_st[i].data(), image.data() + 32 + i * 16, ctx.x87_st[i].size());
    for (size_t i = 0; i < 16; ++i)
        std::memcpy(ctx.xmm[i].u8, image.data() + 160 + i * 16, sizeof(ctx.xmm[i].u8));
}

uint64_t MemorySpace::atomic_alu(uint64_t vaddr, uint64_t value, size_t width, unsigned operation) {
    if (width != 1 && width != 4 && width != 8) throw std::invalid_argument("Invalid atomic width");
    std::lock_guard<std::mutex> lock(atomic_mutex_);
    uint64_t old = 0;
    read_bytes(vaddr, &old, width);
    uint64_t result;
    switch (operation) {
        case 0: result = old + value; break;
        case 1: result = old | value; break;
        case 4: result = old & value; break;
        case 5: result = old - value; break;
        case 6: result = old ^ value; break;
        default: throw std::invalid_argument("Invalid atomic operation");
    }
    write_bytes(vaddr, &result, width);
    return old;
}

uint64_t MemorySpace::atomic_compare_exchange(uint64_t vaddr, uint64_t expected, uint64_t desired, size_t width) {
    if (width != 4 && width != 8) throw std::invalid_argument("Invalid compare-exchange width");
    std::lock_guard<std::mutex> lock(atomic_mutex_);
    uint64_t old = 0;
    read_bytes(vaddr, &old, width);
    if (width == 4) expected = static_cast<uint32_t>(expected);
    if (old == expected) write_bytes(vaddr, &desired, width);
    return old;
}

bool MemorySpace::atomic_compare_exchange128(uint64_t vaddr, uint64_t& expected_low, uint64_t& expected_high,
                                              uint64_t desired_low, uint64_t desired_high) {
    std::lock_guard<std::mutex> lock(atomic_mutex_);
    uint64_t actual[2]{};
    read_bytes(vaddr, actual, sizeof(actual));
    if (actual[0] == expected_low && actual[1] == expected_high) {
        const uint64_t desired[2]{desired_low, desired_high};
        write_bytes(vaddr, desired, sizeof(desired));
        return true;
    }
    expected_low = actual[0];
    expected_high = actual[1];
    return false;
}

void MemorySpace::push64(CpuContext& ctx, uint64_t value) {
    ctx.rsp() -= 8;
    write_bytes(ctx.rsp(), &value, sizeof(value));
}

uint64_t MemorySpace::pop64(CpuContext& ctx) {
    uint64_t value = 0;
    read_bytes(ctx.rsp(), &value, sizeof(value));
    ctx.rsp() += 8;
    return value;
}

} // namespace ps4::runtime
