#pragma once

#include <cstdint>

namespace ps4::loader {

#pragma pack(push, 1)
struct SelfHeader {
    uint32_t magic;
    uint8_t  version;
    uint8_t  mode;
    uint8_t  endian;
    uint8_t  attributes;
    uint32_t key_type;
    uint16_t header_size;
    uint16_t meta_size;
    uint64_t file_size;
    uint16_t num_entries;
    uint16_t flags;
    uint32_t reserved;
};
#pragma pack(pop)

} // namespace ps4::loader
