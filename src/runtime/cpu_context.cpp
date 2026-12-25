#include "runtime/cpu_context.hpp"
#include <string>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace ps4::runtime {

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
    return false;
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
    size_t off = 0;
    try {
        off = translate(vaddr, len);
    } catch (const std::out_of_range& error) {
        const auto caller = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
        uintptr_t caller_offset = caller;
#ifdef _WIN32
        caller_offset -= reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
#endif
        throw std::out_of_range(std::string(error.what()) + " (write caller=" +
                                std::to_string(caller_offset) + ", size=" + std::to_string(len) + ")");
    }
    std::memcpy(mem_.data() + off, src, len);
}

void MemorySpace::read_bytes(uint64_t vaddr, void* dst, size_t len) const {
    size_t off = 0;
    try {
        off = translate(vaddr, len);
    } catch (const std::out_of_range& error) {
        const auto caller = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
        uintptr_t caller_offset = caller;
#ifdef _WIN32
        caller_offset -= reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
#endif
        throw std::out_of_range(std::string(error.what()) + " (read caller=" +
                                std::to_string(caller_offset) + ", size=" + std::to_string(len) + ")");
    }
    std::memcpy(dst, mem_.data() + off, len);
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
