#include "runtime/spirv_emitter.hpp"

#include <algorithm>
#include <unordered_map>

namespace ps4::runtime::gpu {

namespace {

uint32_t spv_op(uint16_t word_count, uint16_t opcode) {
    return (static_cast<uint32_t>(word_count) << 16) | static_cast<uint32_t>(opcode);
}

uint32_t execution_model_for(ShaderStage stage) {
    switch (stage) {
        case ShaderStage::Vertex:   return 0; // Vertex
        case ShaderStage::Geometry: return 3; // Geometry
        case ShaderStage::Pixel:    return 4; // Fragment
        case ShaderStage::Compute:  return 5; // GLCompute
    }
    return 4;
}

} // namespace

std::vector<uint32_t> SpirvEmitter::emit_minimal_module(ShaderStage stage,
                                                        const std::vector<GcnInstruction>& insns) {
    // IDs fixos:
    // 1 = função main, 2 = tipo void, 3 = tipo função, 4 = rótulo de entrada
    // 5 = tipo float32, 6 = tipo vec4<f32>, 7 = constante 1.0f
    uint32_t next_id = 8;

    std::vector<uint32_t> body;
    std::unordered_map<uint8_t, uint32_t> vgpr_ssa;

    auto get_vgpr = [&](uint8_t vreg) -> uint32_t {
        auto it = vgpr_ssa.find(vreg);
        if (it != vgpr_ssa.end()) return it->second;
        return 7u; // Valor padrão 1.0f caso o registrador ainda não tenha sido escrito
    };

    for (const auto& insn : insns) {
        if (insn.kind == GcnOpKind::V_MovB32) {
            vgpr_ssa[insn.dst] = get_vgpr(insn.src0);
        } else if (insn.kind == GcnOpKind::V_AddF32) {
            const uint32_t res_id = next_id++;
            const uint32_t lhs = get_vgpr(insn.src0);
            const uint32_t rhs = get_vgpr(insn.src1);
            // OpFAdd %f32 %res_id %lhs %rhs (opcode 129)
            body.push_back(spv_op(5, 129));
            body.push_back(5u);
            body.push_back(res_id);
            body.push_back(lhs);
            body.push_back(rhs);
            vgpr_ssa[insn.dst] = res_id;
        } else if (insn.kind == GcnOpKind::V_MulF32) {
            const uint32_t res_id = next_id++;
            const uint32_t lhs = get_vgpr(insn.src0);
            const uint32_t rhs = get_vgpr(insn.src1);
            // OpFMul %f32 %res_id %lhs %rhs (opcode 133)
            body.push_back(spv_op(5, 133));
            body.push_back(5u);
            body.push_back(res_id);
            body.push_back(lhs);
            body.push_back(rhs);
            vgpr_ssa[insn.dst] = res_id;
        }
    }

    std::vector<uint32_t> spv;
    spv.push_back(SPIRV_MAGIC);
    spv.push_back(SPIRV_VERSION);
    spv.push_back(0x50533400u); // Identificador do gerador ("PS4\0")
    spv.push_back(next_id);     // Limite superior de IDs
    spv.push_back(0u);          // Schema

    // OpCapability Shader (17)
    spv.push_back(spv_op(2, 17));
    spv.push_back(1u);

    // OpMemoryModel Logical (0) GLSL450 (1) (14)
    spv.push_back(spv_op(3, 14));
    spv.push_back(0u);
    spv.push_back(1u);

    // OpEntryPoint (15)
    spv.push_back(spv_op(5, 15));
    spv.push_back(execution_model_for(stage));
    spv.push_back(1u);
    spv.push_back(0x6E69616Du); // "main"
    spv.push_back(0u);

    // OpExecutionMode %1 OriginUpperLeft (7) para Fragment
    if (stage == ShaderStage::Pixel) {
        spv.push_back(spv_op(3, 16));
        spv.push_back(1u);
        spv.push_back(7u);
    }

    // OpTypeVoid %2 (19)
    spv.push_back(spv_op(2, 19));
    spv.push_back(2u);

    // OpTypeFunction %3 %2 (33)
    spv.push_back(spv_op(3, 33));
    spv.push_back(3u);
    spv.push_back(2u);

    // OpTypeFloat %5 32 (22)
    spv.push_back(spv_op(3, 22));
    spv.push_back(5u);
    spv.push_back(32u);

    // OpTypeVector %6 %5 4 (23)
    spv.push_back(spv_op(4, 23));
    spv.push_back(6u);
    spv.push_back(5u);
    spv.push_back(4u);

    // OpConstant %5 %7 1.0f (43)
    spv.push_back(spv_op(4, 43));
    spv.push_back(5u);
    spv.push_back(7u);
    spv.push_back(0x3F800000u);

    // OpFunction %2 %1 None(0) %3 (54)
    spv.push_back(spv_op(5, 54));
    spv.push_back(2u);
    spv.push_back(1u);
    spv.push_back(0u);
    spv.push_back(3u);

    // OpLabel %4 (248)
    spv.push_back(spv_op(2, 248));
    spv.push_back(4u);

    // Corpo traduzido das instruções GCN
    spv.insert(spv.end(), body.begin(), body.end());

    // OpReturn (253)
    spv.push_back(spv_op(1, 253));

    // OpFunctionEnd (56)
    spv.push_back(spv_op(1, 56));

    return spv;
}

} // namespace ps4::runtime::gpu
