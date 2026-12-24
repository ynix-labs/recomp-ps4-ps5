#pragma once

#include "lifter/types/basic_block.hpp"
#include "lifter/types/coverage_report.hpp"
#include "lifter/types/lifted_function.hpp"
#include "loader/binary_loader.hpp"
#include "loader/nid_resolver.hpp"
#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

namespace ps4::lifter {

enum class PreflightStatus { Decoded, UnknownInstruction, Incomplete };

struct FunctionPreflight {
    PreflightStatus status = PreflightStatus::Incomplete;
    size_t instruction_count = 0;
    uint64_t address = 0;
};

class X86Lifter {
public:
    static std::string reg_name(uint8_t reg_idx);

    /// Verifica a decodificação dos blocos alcançáveis sem emitir C++.
    static FunctionPreflight preflight_function(const uint8_t* code, size_t size,
                                               uint64_t start, size_t limit = 4096);

    static DecodedInsn decode_one(const uint8_t* code, size_t max_len, uint64_t rip);

    /// Recupera todos os blocos básicos alcançáveis intra-função via BFS.
    static std::vector<BasicBlock> recover_basic_blocks(const uint8_t* code,
                                                        size_t max_len,
                                                        uint64_t start_addr,
                                                        size_t max_insns = 4096,
                                                        bool* truncated = nullptr,
                                                        const std::unordered_set<uint64_t>* function_starts = nullptr);

    static LiftedFunction lift_function(const std::string& name,
                                        const uint8_t* code,
                                        size_t max_len,
                                        uint64_t start_addr,
                                        size_t max_insns = 4096,
                                        const std::unordered_set<uint64_t>* function_starts = nullptr);

    /// Lê entradas de uma jump table (endereços de 64 bits) em .rodata apontando para código executável.
    static JumpTableInfo resolve_jump_table(const loader::Ps4Binary& bin,
                                            uint64_t jmp_insn_addr,
                                            uint64_t table_vaddr,
                                            size_t max_entries = 64);

    /// Descobre e levanta o entry_point e funções internas alcançáveis via CallRel32.
    static std::vector<LiftedFunction> lift_program(const loader::Ps4Binary& bin);

    /// Calcula a cobertura de instruções x86-64 e NIDs importados de um binário PS4.
    static CoverageReport analyze_coverage(const loader::Ps4Binary& bin,
                                           const loader::NidResolver& resolver);
};

} // namespace ps4::lifter
