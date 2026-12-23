#pragma once

#include "runtime/types/gcn_instruction.hpp"
#include "runtime/types/shader_header_info.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

constexpr uint32_t SPIRV_MAGIC   = 0x07230203u;
constexpr uint32_t SPIRV_VERSION = 0x00010500u; // SPIR-V 1.5

class GcnShaderDecoder {
public:
    /// Analisa o cabeçalho de um blob PSSL (.sb) ou microcódigo GCN bruto.
    static ShaderHeaderInfo parse_header(const std::vector<uint8_t>& blob);

    /// Decodifica um programa de instruções GCN de 32/64 bits.
    static std::vector<GcnInstruction> decode_program(const std::vector<uint32_t>& dwords);
};

class SpirvEmitter {
public:
    /// Emite um módulo binário SPIR-V mínimo válido para o estágio de shader informado.
    static std::vector<uint32_t> emit_minimal_module(ShaderStage stage,
                                                     const std::vector<GcnInstruction>& insns);
};

} // namespace ps4::runtime::gpu
