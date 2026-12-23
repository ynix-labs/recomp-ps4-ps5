#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/enums/graphics_api_kind.hpp"
#include "runtime/graphics_command_bridge.hpp"
#include "runtime/pm4_parser.hpp"
#include "runtime/types/gnm_frame_stats.hpp"
#include "runtime/types/gpu_context_state.hpp"
#include <cstdint>
#include <string>

namespace ps4::runtime::gpu {

/// Dispositivo de saída de vídeo e submissão de comandos GNM do runtime Orbis OS.
class VideoOutDevice {
public:
    static VideoOutDevice& instance();

    int32_t open(int32_t user_id);
    int32_t register_buffers(int32_t handle, uint32_t start_idx, uint32_t count);
    int32_t submit_flip(int32_t handle, uint32_t buffer_idx);
    void set_graphics_api(GraphicsApiKind api);
    GraphicsApiKind graphics_api() const { return bridge_.active_api(); }
    void submit_gnm_commands(const MemorySpace& mem, uint32_t count, uint64_t cmd_addrs_ptr, uint64_t cmd_sizes_ptr);
    void submit_agc_commands(const MemorySpace& mem, uint32_t count, uint64_t cmd_addrs_ptr, uint64_t cmd_sizes_ptr);

    const GnmFrameStats& stats() const { return stats_; }
    const GpuContextState& gpu_state() const { return gpu_state_; }
    bool vulkan_available() const;
    bool enable_window_mode(uint32_t width, uint32_t height, const std::string& title);
    void close_window();
    bool pump_events();
    bool window_active() const { return window_active_; }
    bool should_close() const { return should_close_; }
    void reset_for_tests();

private:
    VideoOutDevice() = default;
    int32_t next_handle_ = 1;
    uint32_t registered_buffers_ = 0;
    bool window_active_ = false;
    bool should_close_ = false;
    void* native_hwnd_ = nullptr;
    GnmFrameStats stats_{};
    GpuContextState gpu_state_{};
    GraphicsCommandBridge bridge_{};
};

} // namespace ps4::runtime::gpu
