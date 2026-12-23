#pragma once

#include <cstdint>
#include <string>

namespace ps4::loader {

struct LoadedSymbol {
    std::string name;
    uint64_t address = 0;
    uint64_t size = 0;
    uint8_t  type = 0;
    bool     is_imported = false;
};

} // namespace ps4::loader
