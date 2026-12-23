#pragma once

#include "lifter/types/decoded_insn.hpp"
#include <cstdint>
#include <vector>

namespace ps4::lifter {

/// Representa um bloco básico contíguo dentro de uma função decodificada.
struct BasicBlock {
    uint64_t start_addr = 0;
    uint64_t end_addr = 0;
    std::vector<DecodedInsn> insns;
    std::vector<uint64_t> successors;
};

} // namespace ps4::lifter
