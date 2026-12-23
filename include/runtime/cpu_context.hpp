#pragma once

#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace ps4::runtime {

/// 128-bit SSE/XMM register representation.
struct alignas(16) XmmReg {
    union {
        uint8_t  u8[16];
        uint32_t u32[4];
        uint64_t u64[2];
        float    f32[4];
        double   f64[2];
    };
    XmmReg() : u64{0, 0} {}
};

/// x86-64 CPU state matching System V AMD64 ABI (used by PS4 Orbis OS).
/// 0:RAX, 1:RCX, 2:RDX, 3:RBX, 4:RSP, 5:RBP, 6:RSI, 7:RDI, 8..15:R8..R15
struct CpuContext {
    uint64_t regs[16] = {0};
    XmmReg   xmm[16]{};
    uint64_t rip = 0;
    bool zf = false;
    bool sf = false;
    bool cf = false;

    uint64_t& rax() { return regs[0]; }
    uint64_t& rcx() { return regs[1]; }
    uint64_t& rdx() { return regs[2]; }
    uint64_t& rbx() { return regs[3]; }
    uint64_t& rsp() { return regs[4]; }
    uint64_t& rbp() { return regs[5]; }
    uint64_t& rsi() { return regs[6]; }
    uint64_t& rdi() { return regs[7]; }
};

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
