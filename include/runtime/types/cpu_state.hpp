#pragma once

#include "runtime/types/xmm_reg.hpp"
#include <cstdint>

namespace ps4::runtime {

/// x86-64 CPU state matching System V AMD64 ABI (used by PS4 Orbis OS).
/// 0:RAX, 1:RCX, 2:RDX, 3:RBX, 4:RSP, 5:RBP, 6:RSI, 7:RDI, 8..15:R8..R15
struct CpuContext {
    uint64_t regs[16] = {0};
    XmmReg   xmm[16]{};
    XmmReg   ymm_hi[16]{};
    uint64_t rip = 0;
    uint64_t fs_base = 0;
    bool zf = false;
    bool sf = false;
    bool cf = false;
    bool of = false;
    bool pf = false;

    uint64_t& rax() { return regs[0]; }
    uint64_t& rcx() { return regs[1]; }
    uint64_t& rdx() { return regs[2]; }
    uint64_t& rbx() { return regs[3]; }
    uint64_t& rsp() { return regs[4]; }
    uint64_t& rbp() { return regs[5]; }
    uint64_t& rsi() { return regs[6]; }
    uint64_t& rdi() { return regs[7]; }
};

} // namespace ps4::runtime
