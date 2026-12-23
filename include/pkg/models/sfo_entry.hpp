#pragma once

#include <cstdint>
#include <string>

namespace ps4::pkg {

struct SfoEntry {
    std::string key;
    uint16_t format = 0; // 0x0004 = utf8-S, 0x0204 = utf8, 0x0404 = int32
    std::string str_value;
    uint32_t int_value = 0;
};

} // namespace ps4::pkg
