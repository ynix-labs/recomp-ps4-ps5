#pragma once

#include "loader/elf64.hpp"
#include <cstdint>
#include <vector>

namespace ps4::loader {

struct LoadedSegment {
    uint32_t type = 0;
    uint32_t flags = 0;
    uint64_t vaddr = 0;
    uint64_t memsz = 0;
    std::vector<uint8_t> data;

    bool is_executable() const { return (flags & PF_X) != 0; }
    bool is_writable() const { return (flags & PF_W) != 0; }
    bool is_readable() const { return (flags & PF_R) != 0; }
};

} // namespace ps4::loader
