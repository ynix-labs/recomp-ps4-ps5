#pragma once

#include "loader/types/dynamic_module_info.hpp"
#include "loader/types/loaded_segment.hpp"
#include "loader/types/loaded_symbol.hpp"
#include "loader/types/relocation_entry.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::loader {

struct EarlyGlobalPublication {
    uint64_t call_site = 0;
    uint64_t target_address = 0;
    uint64_t global_address = 0;
    uint8_t source_register = 0;
};

struct EarlyCallMove {
    uint64_t original_call_site = 0;
    uint64_t target_address = 0;
    uint64_t before_call_site = 0;
};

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
    std::unordered_map<uint64_t, std::string> hle_overrides;
    std::vector<EarlyGlobalPublication> early_global_publications;
    std::vector<EarlyCallMove> early_call_moves;

    const LoadedSegment* find_segment_for_vaddr(uint64_t vaddr) const;
    std::vector<uint8_t> read_vaddr(uint64_t vaddr, size_t size) const;
};

} // namespace ps4::loader
