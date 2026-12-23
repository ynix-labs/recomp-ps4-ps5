#pragma once

#include "runtime/cpu_context.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

// PM4 Type-3 opcodes (AMD GCN / PS4 GNM)
constexpr uint8_t PM4_IT_NOP              = 0x10;
constexpr uint8_t PM4_IT_DRAW_INDEX_2     = 0x27;
constexpr uint8_t PM4_IT_DRAW_INDEX_AUTO  = 0x2D;
constexpr uint8_t PM4_IT_EVENT_WRITE_EOP  = 0x47;
constexpr uint8_t PM4_IT_SET_CONTEXT_REG  = 0x69;

struct Pm4Packet {
    uint8_t  type = 0;      // 0 = Type-0, 3 = Type-3
    uint8_t  opcode = 0;    // Type-3 IT_* opcode
    uint16_t count = 0;     // Number of DWORDs in payload
    std::vector<uint32_t> payload;
};

struct GnmFrameStats {
    uint64_t submitted_buffers = 0;
    uint64_t parsed_packets = 0;
    uint64_t draw_calls = 0;
    uint64_t flips = 0;
};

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
    bool vulkan_available() const;
    void reset_for_tests();

private:
    VideoOutDevice() = default;
    int32_t next_handle_ = 1;
    uint32_t registered_buffers_ = 0;
    GnmFrameStats stats_{};
};

} // namespace ps4::runtime::gpu
