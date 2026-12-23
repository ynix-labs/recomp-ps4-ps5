#include "runtime/pm4_parser.hpp"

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

} // namespace ps4::runtime::gpu
