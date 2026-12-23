#include "runtime/graphics_command_bridge.hpp"
#include "runtime/pm4_parser.hpp"
#include <vector>

namespace ps4::runtime::gpu {

namespace {

/// Tradutor de pacotes PM4 (PS4 Orbis GNM / GCN) para o estado unificado de GPU.
class GnmCommandTranslator final : public IGraphicsCommandTranslator {
public:
    GraphicsApiKind api_kind() const override { return GraphicsApiKind::OrbisGnm; }

    void submit_command_buffers(const MemorySpace& mem,
                                uint32_t count,
                                uint64_t cmd_addrs_ptr,
                                uint64_t cmd_sizes_ptr,
                                GpuContextState& state,
                                GnmFrameStats& stats) override {
        stats.submitted_buffers += count;
        if (cmd_addrs_ptr == 0 || cmd_sizes_ptr == 0) {
            return;
        }
        for (uint32_t i = 0; i < count; ++i) {
            uint64_t cmd_addr = 0;
            uint32_t cmd_size = 0;
            mem.read_bytes(cmd_addrs_ptr + i * sizeof(uint64_t), &cmd_addr, sizeof(cmd_addr));
            mem.read_bytes(cmd_sizes_ptr + i * sizeof(uint32_t), &cmd_size, sizeof(cmd_size));

            const auto packets = Pm4Parser::parse_command_buffer(mem, cmd_addr, cmd_size);
            stats.parsed_packets += packets.size();
            for (const auto& pkt : packets) {
                if (pkt.type != 3) continue;
                if (pkt.opcode == PM4_IT_DRAW_INDEX_2 || pkt.opcode == PM4_IT_DRAW_INDEX_AUTO) {
                    stats.draw_calls++;
                } else if (pkt.opcode == PM4_IT_SET_CONTEXT_REG && pkt.payload.size() >= 2) {
                    const uint32_t reg_offset = pkt.payload[0] & 0xFFFFu;
                    for (size_t r = 1; r < pkt.payload.size(); ++r) {
                        state.set_context_reg(reg_offset + static_cast<uint32_t>(r - 1), pkt.payload[r]);
                    }
                }
            }
        }
    }
};

/// Tradutor de command buffers AGC (PS5 Prospero / RDNA 2) para o estado unificado de GPU.
class AgcCommandTranslator final : public IGraphicsCommandTranslator {
public:
    GraphicsApiKind api_kind() const override { return GraphicsApiKind::ProsperoAgc; }

    void submit_command_buffers(const MemorySpace& mem,
                                uint32_t count,
                                uint64_t cmd_addrs_ptr,
                                uint64_t cmd_sizes_ptr,
                                GpuContextState& state,
                                GnmFrameStats& stats) override {
        stats.submitted_buffers += count;
        stats.agc_submissions += count;
        if (cmd_addrs_ptr == 0 || cmd_sizes_ptr == 0) {
            return;
        }
        for (uint32_t i = 0; i < count; ++i) {
            uint64_t cmd_addr = 0;
            uint32_t cmd_size = 0;
            mem.read_bytes(cmd_addrs_ptr + i * sizeof(uint64_t), &cmd_addr, sizeof(cmd_addr));
            mem.read_bytes(cmd_sizes_ptr + i * sizeof(uint32_t), &cmd_size, sizeof(cmd_size));

            // Pacotes AGC compatíveis com cabeçalho PM4 Type-3 em RDNA 2 também são contabilizados.
            const auto packets = Pm4Parser::parse_command_buffer(mem, cmd_addr, cmd_size);
            stats.parsed_packets += packets.size();
            for (const auto& pkt : packets) {
                if (pkt.type != 3) continue;
                if (pkt.opcode == PM4_IT_DRAW_INDEX_2 || pkt.opcode == PM4_IT_DRAW_INDEX_AUTO) {
                    stats.draw_calls++;
                } else if (pkt.opcode == PM4_IT_SET_CONTEXT_REG && pkt.payload.size() >= 2) {
                    const uint32_t reg_offset = pkt.payload[0] & 0xFFFFu;
                    for (size_t r = 1; r < pkt.payload.size(); ++r) {
                        state.set_context_reg(reg_offset + static_cast<uint32_t>(r - 1), pkt.payload[r]);
                    }
                }
            }
        }
    }
};

} // namespace

GraphicsCommandBridge::GraphicsCommandBridge() {
    set_api(GraphicsApiKind::OrbisGnm);
}

void GraphicsCommandBridge::set_api(GraphicsApiKind api) {
    if (api == GraphicsApiKind::ProsperoAgc) {
        active_api_ = GraphicsApiKind::ProsperoAgc;
        translator_ = std::make_unique<AgcCommandTranslator>();
    } else {
        active_api_ = GraphicsApiKind::OrbisGnm;
        translator_ = std::make_unique<GnmCommandTranslator>();
    }
}

void GraphicsCommandBridge::submit(const MemorySpace& mem,
                                   uint32_t count,
                                   uint64_t cmd_addrs_ptr,
                                   uint64_t cmd_sizes_ptr,
                                   GpuContextState& state,
                                   GnmFrameStats& stats) {
    if (!translator_) {
        set_api(active_api_);
    }
    translator_->submit_command_buffers(mem, count, cmd_addrs_ptr, cmd_sizes_ptr, state, stats);
}

} // namespace ps4::runtime::gpu
