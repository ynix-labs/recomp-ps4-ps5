#pragma once

#include "loader/types/dynamic_module_info.hpp"
#include "loader/types/loaded_segment.hpp"
#include "loader/types/loaded_symbol.hpp"
#include "loader/types/relocation_entry.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::loader {

struct Ps4Binary {
    std::string source_path;
    bool is_self = false;
    uint16_t elf_type = 0;
    uint64_t entry_point = 0;
    uint64_t init_function = 0;
    std::vector<LoadedSegment> segments;
    std::vector<LoadedSymbol> symbols;
    std::vector<RelocationEntry> relocations;
    DynamicModuleInfo dynamic_info;
    std::vector<uint64_t> additional_entry_points;
    std::vector<uint64_t> startup_functions;

    const LoadedSegment* find_segment_for_vaddr(uint64_t vaddr) const;
    std::vector<uint8_t> read_vaddr(uint64_t vaddr, size_t size) const;
};

} // namespace ps4::loader
