#pragma once

#include <array>
#include <cstdint>

namespace ps4::pkg {

/// Par de chaves AES-128-XTS (tweak e dados) derivado para uma imagem PFS.
struct PfsXtsKeys {
    std::array<uint8_t, 16> tweak_key{};
    std::array<uint8_t, 16> data_key{};
};

} // namespace ps4::pkg
