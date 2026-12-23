#pragma once

#include <cstdint>

namespace ps4::runtime::audio {

/// Estatísticas de saída de áudio acumuladas pelo AudioOutDevice.
struct AudioOutStats {
    uint64_t active_ports = 0;
    uint64_t submitted_buffers = 0;
    uint64_t total_samples = 0;
    uint64_t total_bytes = 0;
};

} // namespace ps4::runtime::audio
