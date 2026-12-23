#pragma once

#include <cstdint>
#include <string>

namespace ps4::runtime::gpu {

enum class GcnOpKind {
    Unknown,
    S_Nop,
    S_EndPgm,
    V_MovB32,
    V_AddF32,
    V_MulF32,
    Export
};

struct GcnInstruction {
    uint32_t offset = 0;
    uint32_t dword0 = 0;
    GcnOpKind kind = GcnOpKind::Unknown;
    uint8_t dst = 0;
    uint8_t src0 = 0;
    uint8_t src1 = 0;
    std::string mnemonic;
};

} // namespace ps4::runtime::gpu
