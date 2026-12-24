#pragma once

#include <cstdint>

namespace ps4::runtime {

/// 128-bit SSE/XMM register representation.
struct alignas(16) XmmReg {
    union {
        uint8_t  u8[16];
        uint16_t u16[8];
        uint32_t u32[4];
        uint64_t u64[2];
        float    f32[4];
        double   f64[2];
    };
    XmmReg() : u64{0, 0} {}
};

} // namespace ps4::runtime
