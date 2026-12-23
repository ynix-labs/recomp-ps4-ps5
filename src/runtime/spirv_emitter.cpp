#include "runtime/spirv_emitter.hpp"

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
                                                        const std::vector<GcnInstruction>& /*insns*/) {
    // IDs SPIR-V: 1 = função main, 2 = tipo void, 3 = tipo função, 4 = rótulo de entrada
    std::vector<uint32_t> spv;
    spv.push_back(SPIRV_MAGIC);
    spv.push_back(SPIRV_VERSION);
    spv.push_back(0x50533400u); // Identificador do gerador ("PS4\0")
    spv.push_back(5u);          // Limite superior de IDs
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

    // OpFunction %2 %1 None(0) %3 (54)
    spv.push_back(spv_op(5, 54));
    spv.push_back(2u);
    spv.push_back(1u);
    spv.push_back(0u);
    spv.push_back(3u);

    // OpLabel %4 (248)
    spv.push_back(spv_op(2, 248));
    spv.push_back(4u);

    // OpReturn (253)
    spv.push_back(spv_op(1, 253));

    // OpFunctionEnd (56)
    spv.push_back(spv_op(1, 56));

    return spv;
}

} // namespace ps4::runtime::gpu
