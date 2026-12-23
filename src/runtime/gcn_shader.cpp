#include "runtime/gcn_shader.hpp"

#include <cstring>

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

ShaderHeaderInfo GcnShaderDecoder::parse_header(const std::vector<uint8_t>& blob) {
    ShaderHeaderInfo info;
    if (blob.size() >= 16 && std::memcmp(blob.data(), "OrbShdr", 7) == 0) {
        info.is_pssl_sb = true;
        info.code_size_bytes = static_cast<uint32_t>(blob.size() - 16);
    } else {
        info.is_pssl_sb = false;
        info.code_size_bytes = static_cast<uint32_t>(blob.size());
    }
    return info;
}

std::vector<GcnInstruction> GcnShaderDecoder::decode_program(const std::vector<uint32_t>& dwords) {
    std::vector<GcnInstruction> out;
    for (size_t i = 0; i < dwords.size(); ++i) {
        const uint32_t dw = dwords[i];
        GcnInstruction insn;
        insn.offset = static_cast<uint32_t>(i * 4);
        insn.dword0 = dw;

        if (dw == 0xBF810000u) {
            insn.kind = GcnOpKind::S_EndPgm;
            insn.mnemonic = "s_endpgm";
            out.push_back(std::move(insn));
            break;
        }
        if ((dw & 0xFFFF0000u) == 0xBF800000u) {
            insn.kind = GcnOpKind::S_Nop;
            insn.mnemonic = "s_nop";
            out.push_back(std::move(insn));
            continue;
        }

        // VOP1 encoding: bits [31:25] == 0x3F (0x7E >> 1)
        if (((dw >> 25) & 0x7Fu) == 0x3Fu) {
            const uint8_t op = static_cast<uint8_t>((dw >> 9) & 0xFFu);
            insn.dst  = static_cast<uint8_t>((dw >> 17) & 0xFFu);
            insn.src0 = static_cast<uint8_t>(dw & 0xFFu);
            if (op == 0x01) {
                insn.kind = GcnOpKind::V_MovB32;
                insn.mnemonic = "v_mov_b32";
            } else {
                insn.mnemonic = "vop1";
            }
            out.push_back(std::move(insn));
            continue;
        }

        // VOP2 encoding: bit [31] == 0
        if ((dw >> 31) == 0u) {
            const uint8_t op = static_cast<uint8_t>((dw >> 25) & 0x3Fu);
            insn.dst  = static_cast<uint8_t>((dw >> 17) & 0xFFu);
            insn.src1 = static_cast<uint8_t>((dw >> 9) & 0xFFu);
            insn.src0 = static_cast<uint8_t>(dw & 0xFFu);
            if (op == 0x03) {
                insn.kind = GcnOpKind::V_AddF32;
                insn.mnemonic = "v_add_f32";
            } else if (op == 0x08) {
                insn.kind = GcnOpKind::V_MulF32;
                insn.mnemonic = "v_mul_f32";
            } else {
                insn.mnemonic = "vop2";
            }
            out.push_back(std::move(insn));
            continue;
        }

        // EXP encoding: bits [31:26] == 0x3E (0xF8 >> 2)
        if (((dw >> 26) & 0x3Fu) == 0x3Eu) {
            insn.kind = GcnOpKind::Export;
            insn.mnemonic = "exp";
            if (i + 1 < dwords.size()) i++; // 64-bit instruction
            out.push_back(std::move(insn));
            continue;
        }

        insn.mnemonic = "unknown";
        out.push_back(std::move(insn));
    }
    return out;
}

std::vector<uint32_t> SpirvEmitter::emit_minimal_module(ShaderStage stage,
                                                        const std::vector<GcnInstruction>& /*insns*/) {
    // SPIR-V IDs: 1 = main fn, 2 = void type, 3 = fn type, 4 = entry label
    std::vector<uint32_t> spv;
    spv.push_back(SPIRV_MAGIC);
    spv.push_back(SPIRV_VERSION);
    spv.push_back(0x50533400u); // Generator ID ("PS4\0")
    spv.push_back(5u);          // Bound (max ID + 1)
    spv.push_back(0u);          // Schema

    // OpCapability Shader (17)
    spv.push_back(spv_op(2, 17));
    spv.push_back(1u); // Shader

    // OpMemoryModel Logical (0) GLSL450 (1) (14)
    spv.push_back(spv_op(3, 14));
    spv.push_back(0u);
    spv.push_back(1u);

    // OpEntryPoint (15): ExecModel, %1, "main\0\0\0\0" (2 words)
    spv.push_back(spv_op(5, 15));
    spv.push_back(execution_model_for(stage));
    spv.push_back(1u);
    spv.push_back(0x6E69616Du); // "main"
    spv.push_back(0u);

    // OpExecutionMode %1 OriginUpperLeft (7) for Fragment stage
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
