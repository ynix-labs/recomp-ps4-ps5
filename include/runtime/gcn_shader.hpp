#pragma once

#include "runtime/types/gcn_instruction.hpp"
#include "runtime/types/shader_header_info.hpp"
#include <cstdint>
#include <vector>

namespace ps4::runtime::gpu {

/// Decodificador de cabeçalhos PSSL (.sb) e microcódigo AMD GCN do PS4.
class GcnShaderDecoder {
public:
    /// Analisa o cabeçalho de um blob PSSL (.sb) ou microcódigo GCN bruto.
    static ShaderHeaderInfo parse_header(const std::vector<uint8_t>& blob);

    /// Decodifica um programa de instruções GCN de 32/64 bits.
    static std::vector<GcnInstruction> decode_program(const std::vector<uint32_t>& dwords);
};

} // namespace ps4::runtime::gpu
