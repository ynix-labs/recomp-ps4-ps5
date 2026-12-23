#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/types/gnm_frame_stats.hpp"
#include "runtime/types/gpu_context_state.hpp"
#include "runtime/types/pm4_packet.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

// PM4 Type-3 opcodes (AMD GCN / PS4 GNM)
constexpr uint8_t PM4_IT_NOP              = 0x10;
constexpr uint8_t PM4_IT_DRAW_INDEX_2     = 0x27;
constexpr uint8_t PM4_IT_DRAW_INDEX_AUTO  = 0x2D;
constexpr uint8_t PM4_IT_EVENT_WRITE_EOP  = 0x47;
constexpr uint8_t PM4_IT_SET_CONTEXT_REG  = 0x69;

class Pm4Parser {
public:
    static std::vector<Pm4Packet> parse_command_buffer(const MemorySpace& mem,
                                                         uint64_t cmd_vaddr,
                                                         uint32_t size_bytes);
};

class VideoOutDevice {
public:
    static VideoOutDevice& instance();

    int32_t open(int32_t user_id);
    int32_t register_buffers(int32_t handle, uint32_t start_idx, uint32_t count);
    int32_t submit_flip(int32_t handle, uint32_t buffer_idx);
    void submit_gnm_commands(const MemorySpace& mem, uint32_t count, uint64_t cmd_addrs_ptr, uint64_t cmd_sizes_ptr);

    const GnmFrameStats& stats() const { return stats_; }
    const GpuContextState& gpu_state() const { return gpu_state_; }
    bool vulkan_available() const;
    void reset_for_tests();

private:
    VideoOutDevice() = default;
    int32_t next_handle_ = 1;
    uint32_t registered_buffers_ = 0;
    GnmFrameStats stats_{};
    GpuContextState gpu_state_{};
};

} // namespace ps4::runtime::gpu
