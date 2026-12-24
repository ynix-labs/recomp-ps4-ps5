#pragma once

#include "lifter/types/decoded_insn.hpp"
#include "lifter/types/jump_table_info.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::lifter {

/// Função decodificada contendo suas instruções e tabelas de salto associadas.
struct LiftedFunction {
    std::string name;
    uint64_t start_addr = 0;
    bool truncated = false;
    std::vector<DecodedInsn> insns;
    std::vector<JumpTableInfo> jump_tables;
};

} // namespace ps4::lifter
