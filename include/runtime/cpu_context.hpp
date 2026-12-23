#pragma once

#include "runtime/types/cpu_state.hpp"
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace ps4::runtime {

class MemorySpace {
public:
    explicit MemorySpace(size_t size_bytes = 16 * 1024 * 1024, uint64_t base_vaddr = 0x00400000);

    uint64_t base() const { return base_vaddr_; }
    size_t size() const { return mem_.size(); }

    void write_bytes(uint64_t vaddr, const void* src, size_t len);
    void read_bytes(uint64_t vaddr, void* dst, size_t len) const;

    uint64_t read64(uint64_t vaddr) const {
        uint64_t v = 0;
        read_bytes(vaddr, &v, sizeof(v));
        return v;
    }

    uint32_t read32(uint64_t vaddr) const {
        uint32_t v = 0;
        read_bytes(vaddr, &v, sizeof(v));
        return v;
    }

    void write32(uint64_t vaddr, uint32_t value) {
        write_bytes(vaddr, &value, sizeof(value));
    }

    void write64(uint64_t vaddr, uint64_t value) {
        write_bytes(vaddr, &value, sizeof(value));
    }

    void push64(CpuContext& ctx, uint64_t value);
    uint64_t pop64(CpuContext& ctx);

private:
    size_t translate(uint64_t vaddr, size_t len) const;

    uint64_t base_vaddr_;
    std::vector<uint8_t> mem_;
};

} // namespace ps4::runtime
