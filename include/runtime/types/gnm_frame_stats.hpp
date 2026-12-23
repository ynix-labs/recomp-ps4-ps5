#pragma once

#include <cstdint>

namespace ps4::runtime::gpu {

struct GnmFrameStats {
    uint64_t submitted_buffers = 0;
    uint64_t parsed_packets = 0;
    uint64_t draw_calls = 0;
    uint64_t flips = 0;
    uint64_t agc_submissions = 0;
};

} // namespace ps4::runtime::gpu
