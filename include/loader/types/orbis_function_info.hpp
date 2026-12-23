#pragma once

#include <string>

namespace ps4::loader {

struct OrbisFunctionInfo {
    std::string nid;
    std::string module_name;
    std::string symbol_name;
    std::string hle_stub_name;
};

} // namespace ps4::loader
