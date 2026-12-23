#pragma once

#include "runtime/enums/shader_stage.hpp"
#include "runtime/types/gcn_instruction.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

constexpr uint32_t SPIRV_MAGIC   = 0x07230203u;
constexpr uint32_t SPIRV_VERSION = 0x00010500u; // SPIR-V 1.5

/// Emissor de módulos binários SPIR-V a partir de instruções GCN decodificadas.
class SpirvEmitter {
public:
    /// Emite um módulo binário SPIR-V mínimo válido para o estágio de shader informado.
    static std::vector<uint32_t> emit_minimal_module(ShaderStage stage,
                                                     const std::vector<GcnInstruction>& insns);
};

} // namespace ps4::runtime::gpu
