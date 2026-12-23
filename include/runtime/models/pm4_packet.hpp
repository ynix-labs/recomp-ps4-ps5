#pragma once

#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

struct Pm4Packet {
    uint8_t  type = 0;      // 0 = Type-0, 3 = Type-3
    uint8_t  opcode = 0;    // Type-3 IT_* opcode
    uint16_t count = 0;     // Number of DWORDs in payload
    std::vector<uint32_t> payload;
};

} // namespace ps4::runtime::gpu
