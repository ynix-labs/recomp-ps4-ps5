#pragma once

#include <string>
#include <vector>

namespace ps4::loader {

struct DynamicModuleInfo {
    std::string soname;
    std::vector<std::string> needed_modules;
};

} // namespace ps4::loader
