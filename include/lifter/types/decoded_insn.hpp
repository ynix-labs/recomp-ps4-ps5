#pragma once

#include "lifter/enums/op_kind.hpp"
#include <cstdint>
#include <string>

namespace ps4::lifter {

struct DecodedInsn {
    uint64_t address = 0;
    uint8_t  length = 0;
    OpKind   kind = OpKind::Unknown;
    uint8_t  dst_reg = 0;
    uint8_t  src_reg = 0;
    uint8_t  index_reg = 0;
    uint8_t  scale = 1;
    uint8_t  mem_index = 4; // 4 = sem índice SIB
    uint8_t  mem_scale = 1;
    int64_t  imm = 0;
    int64_t  mem_disp = 0;
    uint64_t target_addr = 0;
    bool     is_64bit = true;
    bool     is_16bit = false;
    bool     dst_byte_high = false;
    bool     src_byte_high = false;
    bool     locked = false;
    std::string raw_mnemonic;
};

} // namespace ps4::lifter
