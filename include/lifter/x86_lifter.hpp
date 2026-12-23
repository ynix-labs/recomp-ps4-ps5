#pragma once

#include "lifter/models/lifted_function.hpp"
#include "loader/binary_loader.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::lifter {

class X86Lifter {
public:
    static std::string reg_name(uint8_t reg_idx);

    static DecodedInsn decode_one(const uint8_t* code, size_t max_len, uint64_t rip);

    static LiftedFunction lift_function(const std::string& name,
                                        const uint8_t* code,
                                        size_t max_len,
                                        uint64_t start_addr,
                                        size_t max_insns = 512);

    /// Discovers and lifts entry_point plus all reachable internal CallRel32 functions.
    static std::vector<LiftedFunction> lift_program(const loader::Ps4Binary& bin);
};

} // namespace ps4::lifter
