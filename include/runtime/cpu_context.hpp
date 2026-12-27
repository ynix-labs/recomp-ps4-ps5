#pragma once

#include "runtime/types/cpu_state.hpp"
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <mutex>

namespace ps4::runtime {

class MemorySpace {
public:
    explicit MemorySpace(size_t size_bytes = 16 * 1024 * 1024, uint64_t base_vaddr = 0x00400000);

    uint64_t base() const { return base_vaddr_; }
    size_t size() const { return mem_.size(); }

    struct Region {
        uint64_t start = 0, end = 0, offset = 0;
        uint32_t protection = 0, type = 0, flags = 0;
    };
    void add_region(Region region);
    bool query_region(uint64_t address, Region& region) const;
    std::vector<Region> regions() const;
    bool map_sparse_region(uint64_t start, uint64_t size, uint32_t protection, uint64_t physical);
    uint64_t map_sparse_dynamic(uint64_t size, uint64_t alignment, uint32_t protection, uint64_t physical);
    void configure_dynamic_range(uint64_t begin, uint64_t end);
    uint64_t map_dynamic(uint64_t size, uint64_t alignment, uint32_t protection, uint64_t physical);
    void set_guest_pc(uint64_t guest_pc) { active_guest_pc_ = guest_pc; }
    static uint64_t current_guest_pc() { return active_guest_pc_; }
    void write_bytes(uint64_t vaddr, const void* src, size_t len);
    void read_bytes(uint64_t vaddr, void* dst, size_t len) const;
    void fxsave(const CpuContext& ctx, uint64_t vaddr, bool wide = false);
    void fxrstor(CpuContext& ctx, uint64_t vaddr, bool wide = false) const;
    uint64_t atomic_alu(uint64_t vaddr, uint64_t value, size_t width, unsigned operation);
    uint64_t atomic_compare_exchange(uint64_t vaddr, uint64_t expected, uint64_t desired, size_t width);
    bool atomic_compare_exchange128(uint64_t vaddr, uint64_t& expected_low, uint64_t& expected_high,
                                    uint64_t desired_low, uint64_t desired_high);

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
    static thread_local uint64_t active_guest_pc_;
    size_t translate(uint64_t vaddr, size_t len) const;

    uint64_t base_vaddr_;
    std::vector<uint8_t> mem_;
    mutable std::mutex regions_mutex_;
    mutable std::mutex sparse_mutex_;
    std::mutex atomic_mutex_;
    std::vector<Region> regions_;
    std::vector<Region> sparse_regions_;
    std::unordered_map<uint64_t, std::array<uint8_t, 4096>> sparse_pages_;
    uint64_t dynamic_cursor_ = 0, dynamic_end_ = 0;
};

} // namespace ps4::runtime
