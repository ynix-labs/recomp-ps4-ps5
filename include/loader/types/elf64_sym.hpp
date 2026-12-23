#pragma once

#include <cstdint>

namespace ps4::loader {

#pragma pack(push, 1)
struct Elf64_Sym {
    uint32_t st_name;
    uint8_t  st_info;
    uint8_t  st_other;
    uint16_t st_shndx;
    uint64_t st_value;
    uint64_t st_size;
};
#pragma pack(pop)

} // namespace ps4::loader
