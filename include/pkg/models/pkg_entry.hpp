#pragma once

#include <cstdint>
#include <string>

namespace ps4::pkg {

struct PkgEntry {
    uint32_t id = 0;
    uint32_t filename_offset = 0;
    uint32_t flags1 = 0;
    uint32_t flags2 = 0;
    uint32_t offset = 0;
    uint32_t size = 0;
    std::string resolved_name;

    bool is_encrypted() const { return (flags1 & 0x80000000u) != 0; }
};

} // namespace ps4::pkg
