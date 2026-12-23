#include "runtime/gcn_shader.hpp"

#include <cstring>

namespace ps4::runtime::gpu {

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

        // Codificação VOP1: bits [31:25] == 0x3F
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

        // Codificação VOP2: bit [31] == 0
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

        // Codificação EXP: bits [31:26] == 0x3E
        if (((dw >> 26) & 0x3Fu) == 0x3Eu) {
            insn.kind = GcnOpKind::Export;
            insn.mnemonic = "exp";
            if (i + 1 < dwords.size()) i++;
            out.push_back(std::move(insn));
            continue;
        }

        insn.mnemonic = "unknown";
        out.push_back(std::move(insn));
    }
    return out;
}

} // namespace ps4::runtime::gpu
