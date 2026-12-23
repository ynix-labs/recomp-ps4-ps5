#pragma once

#include <cstdint>

namespace ps4::pkg {

/// Tipos de conteúdo suportados no cabeçalho de pacotes PS4 (.pkg).
enum class ContentType : uint32_t {
    Unknown = 0,
    GameData = 0x1A,
    AddOn = 0x1B,
    Patch = 0x1C,
    App = 0x1D
};

} // namespace ps4::pkg
