#pragma once

#include <string>

namespace ps4::emitter {

struct EmitOptions {
    std::string project_name = "RecompiledPs4App";
    std::string recomp_root; // Optional path to repo root for standalone CMake builds
};

} // namespace ps4::emitter
