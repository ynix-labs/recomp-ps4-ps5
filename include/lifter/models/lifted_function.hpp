#pragma once

#include "lifter/models/decoded_insn.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::lifter {

struct LiftedFunction {
    std::string name;
    uint64_t start_addr = 0;
    std::vector<DecodedInsn> insns;
};

} // namespace ps4::lifter
