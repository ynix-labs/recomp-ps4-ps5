#pragma once

#include "loader/models/loaded_segment.hpp"
#include "loader/models/loaded_symbol.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::loader {

struct Ps4Binary {
    std::string source_path;
    bool is_self = false;
    uint16_t elf_type = 0;
    uint64_t entry_point = 0;
    std::vector<LoadedSegment> segments;
    std::vector<LoadedSymbol> symbols;

    const LoadedSegment* find_segment_for_vaddr(uint64_t vaddr) const;
    std::vector<uint8_t> read_vaddr(uint64_t vaddr, size_t size) const;
};

} // namespace ps4::loader
