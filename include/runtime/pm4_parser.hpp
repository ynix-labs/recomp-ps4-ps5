#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/types/pm4_packet.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

// Opcodes PM4 Type-3 (AMD GCN / PS4 GNM)
constexpr uint8_t PM4_IT_NOP              = 0x10;
constexpr uint8_t PM4_IT_DRAW_INDEX_2     = 0x27;
constexpr uint8_t PM4_IT_DRAW_INDEX_AUTO  = 0x2D;
constexpr uint8_t PM4_IT_EVENT_WRITE_EOP  = 0x47;
constexpr uint8_t PM4_IT_SET_CONTEXT_REG  = 0x69;

/// Decodificador de command buffers PM4 (Type-0 e Type-3) da GPU do PS4.
class Pm4Parser {
public:
    /// Analisa um command buffer PM4 mapeado na MemorySpace.
    static std::vector<Pm4Packet> parse_command_buffer(const MemorySpace& mem,
                                                         uint64_t cmd_vaddr,
                                                         uint32_t size_bytes);
};

} // namespace ps4::runtime::gpu
