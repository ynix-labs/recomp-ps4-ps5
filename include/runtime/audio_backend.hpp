#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/types/audio_out_stats.hpp"
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace ps4::runtime::audio {

/// Dispositivo de saída de áudio PCM do runtime Orbis OS (sceAudioOut*).
class AudioOutDevice {
public:
    static AudioOutDevice& instance();

    int32_t open(int32_t user_id,
                 int32_t type,
                 int32_t index,
                 uint32_t len,
                 uint32_t freq,
                 uint32_t param);

    int32_t output(int32_t handle, const MemorySpace& mem, uint64_t pcm_ptr);
    int32_t close(int32_t handle);

    const AudioOutStats& stats() const { return stats_; }
    const std::vector<uint8_t>& last_pcm_buffer() const { return last_pcm_buffer_; }
    void reset_for_tests();

private:
    AudioOutDevice() = default;

    struct PortInfo {
        uint32_t grain = 256;
        uint32_t freq = 48000;
        uint32_t channels = 2;
    };

    mutable std::mutex mutex_;
    int32_t next_handle_ = 1;
    std::unordered_map<int32_t, PortInfo> ports_;
    AudioOutStats stats_{};
    std::vector<uint8_t> last_pcm_buffer_;
};

} // namespace ps4::runtime::audio
