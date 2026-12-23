#pragma once

#include "runtime/enums/gcn_op_kind.hpp"
#include <cstdint>
#include <string>

namespace ps4::runtime::gpu {

/// Representação de uma instrução AMD GCN decodificada.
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
