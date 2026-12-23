#include "runtime/gpu_backend.hpp"

#include <cstring>

namespace ps4::runtime::gpu {

std::vector<Pm4Packet> Pm4Parser::parse_command_buffer(const MemorySpace& mem,
                                                       uint64_t cmd_vaddr,
                                                       uint32_t size_bytes) {
    std::vector<Pm4Packet> packets;
    if (cmd_vaddr == 0 || size_bytes < 4) {
        return packets;
    }

    const uint32_t dword_count = size_bytes / 4;
    std::vector<uint32_t> dwords(dword_count, 0);
    mem.read_bytes(cmd_vaddr, dwords.data(), dword_count * sizeof(uint32_t));

    size_t i = 0;
    while (i < dwords.size()) {
        const uint32_t hdr = dwords[i++];
        const uint8_t pkt_type = static_cast<uint8_t>((hdr >> 30) & 0x3);

        if (pkt_type == 3) {
            const uint16_t count = static_cast<uint16_t>(((hdr >> 16) & 0x3FFF) + 1);
            const uint8_t opcode = static_cast<uint8_t>((hdr >> 8) & 0xFF);

            Pm4Packet pkt;
            pkt.type = 3;
            pkt.opcode = opcode;
            pkt.count = count;
            for (uint16_t k = 0; k < count && i < dwords.size(); ++k) {
                pkt.payload.push_back(dwords[i++]);
            }
            packets.push_back(std::move(pkt));
        } else if (pkt_type == 0) {
            const uint16_t count = static_cast<uint16_t>(((hdr >> 16) & 0x3FFF) + 1);
            Pm4Packet pkt;
            pkt.type = 0;
            pkt.count = count;
            for (uint16_t k = 0; k < count && i < dwords.size(); ++k) {
                pkt.payload.push_back(dwords[i++]);
            }
            packets.push_back(std::move(pkt));
        } else {
            break;
        }
    }

    return packets;
}

VideoOutDevice& VideoOutDevice::instance() {
    static VideoOutDevice dev;
    return dev;
}

bool VideoOutDevice::vulkan_available() const {
#ifdef PS4_HAS_VULKAN
    return true;
#else
    return false;
#endif
}

int32_t VideoOutDevice::open(int32_t /*user_id*/) {
    return next_handle_++;
}

int32_t VideoOutDevice::register_buffers(int32_t handle, uint32_t /*start_idx*/, uint32_t count) {
    if (handle <= 0) return -1;
    registered_buffers_ += count;
    return 0;
}

int32_t VideoOutDevice::submit_flip(int32_t handle, uint32_t /*buffer_idx*/) {
    if (handle <= 0) return -1;
    stats_.flips++;
    return 0;
}

void VideoOutDevice::submit_gnm_commands(const MemorySpace& mem,
                                         uint32_t count,
                                         uint64_t cmd_addrs_ptr,
                                         uint64_t cmd_sizes_ptr) {
    stats_.submitted_buffers += count;
    if (cmd_addrs_ptr == 0 || cmd_sizes_ptr == 0) {
        return;
    }

    for (uint32_t i = 0; i < count; ++i) {
        uint64_t cmd_addr = 0;
        uint32_t cmd_size = 0;
        mem.read_bytes(cmd_addrs_ptr + i * sizeof(uint64_t), &cmd_addr, sizeof(cmd_addr));
        mem.read_bytes(cmd_sizes_ptr + i * sizeof(uint32_t), &cmd_size, sizeof(cmd_size));

        const auto packets = Pm4Parser::parse_command_buffer(mem, cmd_addr, cmd_size);
        stats_.parsed_packets += packets.size();
        for (const auto& pkt : packets) {
            if (pkt.type != 3) continue;
            if (pkt.opcode == PM4_IT_DRAW_INDEX_2 || pkt.opcode == PM4_IT_DRAW_INDEX_AUTO) {
                stats_.draw_calls++;
            } else if (pkt.opcode == PM4_IT_SET_CONTEXT_REG && pkt.payload.size() >= 2) {
                const uint32_t reg_offset = pkt.payload[0] & 0xFFFFu;
                for (size_t r = 1; r < pkt.payload.size(); ++r) {
                    gpu_state_.set_context_reg(reg_offset + static_cast<uint32_t>(r - 1), pkt.payload[r]);
                }
            }
        }
    }
}

void VideoOutDevice::reset_for_tests() {
    next_handle_ = 1;
    registered_buffers_ = 0;
    stats_ = GnmFrameStats{};
    gpu_state_ = GpuContextState{};
}

} // namespace ps4::runtime::gpu
