#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps4::loader {

struct DynamicModuleInfo {
    std::string soname;
    std::vector<std::string> needed_modules;
    std::unordered_map<uint8_t, std::string> import_module_names;
    std::unordered_map<uint8_t, std::string> import_library_names;
};

} // namespace ps4::loader
