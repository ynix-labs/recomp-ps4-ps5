#pragma once

#include <cstdint>

namespace ps4::loader {

#pragma pack(push, 1)
struct Elf64_Dyn {
    int64_t  d_tag;
    uint64_t d_val;
};
#pragma pack(pop)

} // namespace ps4::loader
