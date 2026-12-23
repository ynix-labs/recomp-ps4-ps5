#pragma once

#include <cstdint>

namespace ps4::loader {

#pragma pack(push, 1)
struct Elf64_Rela {
    uint64_t r_offset;
    uint64_t r_info;
    int64_t  r_addend;
};
#pragma pack(pop)

} // namespace ps4::loader
