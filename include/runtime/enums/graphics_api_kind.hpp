#pragma once

namespace ps4::runtime::gpu {

/// API gráfica alvo utilizada pelo jogo (PS4 Orbis GNM ou PS5 Prospero AGC).
enum class GraphicsApiKind {
    Unknown,
    OrbisGnm,
    ProsperoAgc
};

} // namespace ps4::runtime::gpu
