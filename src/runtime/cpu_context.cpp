#include "runtime/cpu_context.hpp"
#include <string>

namespace ps4::runtime {

MemorySpace::MemorySpace(size_t size_bytes, uint64_t base_vaddr)
    : base_vaddr_(base_vaddr), mem_(size_bytes, 0) {}

size_t MemorySpace::translate(uint64_t vaddr, size_t len) const {
    if (vaddr < base_vaddr_) {
        throw std::out_of_range("Virtual address below mapped memory base: " + std::to_string(vaddr));
    }
    const uint64_t offset = vaddr - base_vaddr_;
    if (offset > mem_.size() || len > mem_.size() - static_cast<size_t>(offset)) {
        throw std::out_of_range("Virtual address exceeds mapped memory size: " + std::to_string(vaddr));
    }
    return static_cast<size_t>(offset);
}

void MemorySpace::write_bytes(uint64_t vaddr, const void* src, size_t len) {
    const size_t off = translate(vaddr, len);
    std::memcpy(mem_.data() + off, src, len);
}

void MemorySpace::read_bytes(uint64_t vaddr, void* dst, size_t len) const {
    const size_t off = translate(vaddr, len);
    std::memcpy(dst, mem_.data() + off, len);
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
