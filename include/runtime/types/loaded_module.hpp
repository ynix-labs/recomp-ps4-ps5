#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>

namespace ps4::runtime {

/// Representa um módulo dinâmico PRX/SPRX carregado no runtime Orbis OS.
struct LoadedModule {
    int32_t handle = 0;
    std::string path;
    bool active = true;
    std::unordered_map<std::string, uint64_t> symbols;
};

} // namespace ps4::runtime
