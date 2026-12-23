#pragma once

#include <cstdint>

namespace ps4::loader {

#pragma pack(push, 1)
struct SelfEntry {
    uint64_t flags;
    uint64_t offset;
    uint64_t compressed_size;
    uint64_t uncompressed_size;

    bool is_encrypted() const  { return (flags & 0x02ULL) != 0; }
    bool is_signed() const     { return (flags & 0x04ULL) != 0; }
    bool is_compressed() const { return (flags & 0x08ULL) != 0; }
    bool has_blocks() const    { return (flags & 0x800ULL) != 0; }
    uint32_t segment_index() const { return static_cast<uint32_t>((flags >> 20) & 0xFFFULL); }
};
#pragma pack(pop)

} // namespace ps4::loader
