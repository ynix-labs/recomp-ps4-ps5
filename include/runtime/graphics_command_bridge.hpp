#pragma once

#include "runtime/cpu_context.hpp"
#include "runtime/enums/graphics_api_kind.hpp"
#include "runtime/types/gnm_frame_stats.hpp"
#include "runtime/types/gpu_context_state.hpp"
#include <cstdint>
#include <memory>

namespace ps4::runtime::gpu {

/// Interface intermediária de tradução de comandos gráficos (GNM/PM4 no PS4 e AGC no PS5)
/// para o estado unificado do pipeline Vulkan/SPIR-V.
class IGraphicsCommandTranslator {
public:
    virtual ~IGraphicsCommandTranslator() = default;

    /// Retorna a API gráfica atendida por este tradutor.
    virtual GraphicsApiKind api_kind() const = 0;

    /// Traduz e submete command buffers da memória virtual para o estado unificado de GPU.
    virtual void submit_command_buffers(const MemorySpace& mem,
                                        uint32_t count,
                                        uint64_t cmd_addrs_ptr,
                                        uint64_t cmd_sizes_ptr,
                                        GpuContextState& state,
                                        GnmFrameStats& stats) = 0;
};

/// Ponte unificada que seleciona e executa o tradutor gráfico ativo (GNM ou AGC).
class GraphicsCommandBridge {
public:
    GraphicsCommandBridge();

    /// Seleciona a API gráfica ativa (`OrbisGnm` ou `ProsperoAgc`).
    void set_api(GraphicsApiKind api);

    /// Retorna a API gráfica atualmente configurada.
    GraphicsApiKind active_api() const { return active_api_; }

    /// Submete command buffers usando o tradutor da API ativa.
    void submit(const MemorySpace& mem,
                uint32_t count,
                uint64_t cmd_addrs_ptr,
                uint64_t cmd_sizes_ptr,
                GpuContextState& state,
                GnmFrameStats& stats);

private:
    GraphicsApiKind active_api_ = GraphicsApiKind::OrbisGnm;
    std::unique_ptr<IGraphicsCommandTranslator> translator_;
};

} // namespace ps4::runtime::gpu
