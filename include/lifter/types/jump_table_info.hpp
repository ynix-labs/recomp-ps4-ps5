#pragma once

#include <cstdint>
#include <vector>

namespace ps4::lifter {

/// Descreve uma tabela de saltos (switch/case) localizada em .rodata.
struct JumpTableInfo {
    uint64_t jmp_insn_addr = 0;
    uint64_t table_vaddr = 0;
    std::vector<uint64_t> targets;
};

} // namespace ps4::lifter
