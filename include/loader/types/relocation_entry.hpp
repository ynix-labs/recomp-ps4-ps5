#pragma once

#include <cstdint>
#include <string>

namespace ps4::loader {

struct RelocationEntry {
    uint64_t offset = 0;
    uint32_t type = 0;
    uint32_t sym_index = 0;
    int64_t  addend = 0;
    std::string symbol_name;
    bool sce_dynamic = false;
};

} // namespace ps4::loader
