#pragma once

#include <array>
#include <cstdint>

namespace ps4::vfs {

using Key256  = std::array<uint8_t, 32>;
using Nonce96 = std::array<uint8_t, 12>;
using Tag128  = std::array<uint8_t, 16>;

} // namespace ps4::vfs
