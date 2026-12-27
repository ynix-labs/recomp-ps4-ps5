#pragma once

#include "runtime/types/xmm_reg.hpp"
#include <array>
#include <cstdint>

namespace ps4::runtime {

/// x86-64 CPU state matching System V AMD64 ABI (used by PS4 Orbis OS).
/// 0:RAX, 1:RCX, 2:RDX, 3:RBX, 4:RSP, 5:RBP, 6:RSI, 7:RDI, 8..15:R8..R15
struct CpuContext {
    uint64_t regs[16] = {0};
    std::array<uint16_t, 6> segment_selectors = {0, 0x33, 0x2B, 0, 0, 0};
    std::array<uint8_t, 16> signal_mask{};
    XmmReg   xmm[16]{};
    XmmReg   ymm_hi[16]{};
    std::array<std::array<uint8_t, 10>, 8> x87_st{};
    uint64_t rip = 0;
    uint64_t fs_base = 0;
    uint64_t x87_instruction_pointer = 0;
    uint64_t x87_data_pointer = 0;
    uint16_t x87_control_word = 0x037F;
    uint16_t x87_status_word = 0;
    uint16_t x87_opcode = 0;
    uint8_t x87_tag_word = 0;
    uint32_t mxcsr = 0x1F80;
    uint32_t mxcsr_mask = 0x0000FFFF;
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

    uint64_t rflags() const {
        return 0x2ULL
            | (cf ? 0x001ULL : 0ULL)
            | (pf ? 0x004ULL : 0ULL)
            | (zf ? 0x040ULL : 0ULL)
            | (sf ? 0x080ULL : 0ULL)
            | (of ? 0x800ULL : 0ULL);
    }
};

} // namespace ps4::runtime
