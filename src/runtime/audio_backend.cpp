#include "runtime/audio_backend.hpp"

namespace ps4::runtime::audio {

AudioOutDevice& AudioOutDevice::instance() {
    static AudioOutDevice dev;
    return dev;
}

int32_t AudioOutDevice::open(int32_t /*user_id*/,
                             int32_t /*type*/,
                             int32_t /*index*/,
                             uint32_t len,
                             uint32_t freq,
                             uint32_t param) {
    std::lock_guard<std::mutex> lock(mutex_);
    PortInfo port;
    port.grain = (len > 0) ? len : 256;
    port.freq = (freq > 0) ? freq : 48000;
    // Param 0 = S16 Mono (1 canal); demais formatos padrão = S16 Stereo (2 canais).
    port.channels = ((param & 0xFFu) == 0) ? 1 : 2;

    const int32_t handle = next_handle_++;
    ports_[handle] = port;
    stats_.active_ports = ports_.size();
    return handle;
}

int32_t AudioOutDevice::output(int32_t handle, const MemorySpace& mem, uint64_t pcm_ptr) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = ports_.find(handle);
    if (it == ports_.end()) {
        return -1;
    }

    const PortInfo& port = it->second;
    const size_t bytes = static_cast<size_t>(port.grain) * port.channels * sizeof(int16_t);
    if (pcm_ptr != 0 && bytes > 0) {
        last_pcm_buffer_.resize(bytes);
        mem.read_bytes(pcm_ptr, last_pcm_buffer_.data(), bytes);
    }

    stats_.submitted_buffers++;
    stats_.total_samples += port.grain;
    stats_.total_bytes += bytes;
    return 0;
}

int32_t AudioOutDevice::close(int32_t handle) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (ports_.erase(handle) == 0) {
        return -1;
    }
    stats_.active_ports = ports_.size();
    return 0;
}

void AudioOutDevice::reset_for_tests() {
    std::lock_guard<std::mutex> lock(mutex_);
    ports_.clear();
    next_handle_ = 1;
    stats_ = AudioOutStats{};
    last_pcm_buffer_.clear();
}

} // namespace ps4::runtime::audio
