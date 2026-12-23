#pragma once

#include <cstdint>

namespace ps4::runtime::pad {

#pragma pack(push, 1)
/// Estrutura binária ScePadData compatível com Orbis OS (DualShock 4).
struct ScePadData {
    uint32_t buttons = 0;
    uint8_t  left_stick_x = 128;
    uint8_t  left_stick_y = 128;
    uint8_t  right_stick_x = 128;
    uint8_t  right_stick_y = 128;
    uint8_t  l2_analog = 0;
    uint8_t  r2_analog = 0;
    uint8_t  padding[2]{};
    uint64_t timestamp = 0;
    uint8_t  connected = 1;
    uint8_t  reserved[7]{};
};
#pragma pack(pop)

} // namespace ps4::runtime::pad
