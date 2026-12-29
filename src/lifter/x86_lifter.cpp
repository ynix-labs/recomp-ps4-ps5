#include "lifter/x86_lifter.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <map>
#include <queue>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace ps4::lifter {

namespace {

int32_t read_i32(const uint8_t* p) {
    int32_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

int16_t read_i16(const uint8_t* p) {
    int16_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

int64_t read_i64(const uint8_t* p) {
    int64_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

std::string hex_fn_name(uint64_t addr) {
    std::ostringstream ss;
    ss << "sub_" << std::hex << std::nouppercase << addr;
    return ss.str();
}

std::string cpp_fn_name(const std::string& raw, uint64_t addr) {
    const bool valid = !raw.empty() &&
        ((raw[0] >= 'a' && raw[0] <= 'z') || (raw[0] >= 'A' && raw[0] <= 'Z') || raw[0] == '_') &&
        std::all_of(raw.begin() + 1, raw.end(), [](unsigned char ch) {
            return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                   (ch >= '0' && ch <= '9') || ch == '_';
        });
    if (valid) return raw;
    std::string name = "fn_";
    name.reserve(raw.size() + 24);
    for (const unsigned char ch : raw) {
        name.push_back((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                       (ch >= '0' && ch <= '9') || ch == '_' ? static_cast<char>(ch) : '_');
    }
    name += "_" + hex_fn_name(addr);
    return name;
}

struct MemOperand {
    uint8_t base = 0;
    uint8_t index = 4;
    uint8_t scale = 1;
    int64_t disp = 0;
    bool ok = false;
};

MemOperand parse_mem_operand(const uint8_t* code,
                             size_t max_len,
                             size_t& pos,
                             uint8_t mod,
                             uint8_t rm,
                             bool rex_b,
                             bool rex_x) {
    MemOperand m;
    // Callers may pass either the raw ModRM r/m field or a register index
    // with REX.B already applied. Apply it once for non-SIB base registers.
    m.base = rm;
    if (rex_b && (m.base & 0x08) == 0) m.base = static_cast<uint8_t>(m.base | 0x08);
    if ((rm & 7) == 4) {
        if (pos >= max_len) return m;
        const uint8_t sib = code[pos++];
        m.scale = static_cast<uint8_t>(1u << ((sib >> 6) & 3));
        const uint8_t raw_idx = static_cast<uint8_t>(((sib >> 3) & 7) | (rex_x ? 8 : 0));
        m.index = (raw_idx == 4) ? 4 : raw_idx;
        m.base = static_cast<uint8_t>((sib & 7) | (rex_b ? 8 : 0));
        if (mod == 0 && (sib & 7) == 5) {
            // In SIB form, mod=00/base=101 means no base register.
            // REX.B does not turn this encoding into R13.
            m.base = 0xFF;
            if (pos + 4 > max_len) return m;
            m.disp = read_i32(code + pos);
            pos += 4;
            m.ok = true;
            return m;
        }
    }
    if (mod == 1) {
        if (pos + 1 > max_len) return m;
        m.disp = static_cast<int8_t>(code[pos++]);
    } else if (mod == 2) {
        if (pos + 4 > max_len) return m;
        m.disp = read_i32(code + pos);
        pos += 4;
    }
    m.ok = true;
    return m;
}

} // namespace

std::string X86Lifter::reg_name(uint8_t reg_idx) {
    static const char* kNames[16] = {
        "rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
        "r8",  "r9",  "r10", "r11", "r12", "r13", "r14", "r15"
    };
    return kNames[reg_idx & 0x0F];
}

DecodedInsn X86Lifter::decode_one(const uint8_t* code, size_t max_len, uint64_t rip) {
    DecodedInsn insn;
    insn.address = rip;
    if (max_len == 0) {
        return insn;
    }

    size_t pos = 0;
    bool pfx_66 = false;
    bool pfx_f2 = false;
    bool pfx_f3 = false;
    bool pfx_lock = false;
    bool pfx_fs = false;

    while (pos < max_len) {
        const uint8_t b = code[pos];
        if (b == 0x66) { pfx_66 = true; pos++; }
        else if (b == 0x64) { pfx_fs = true; pos++; }
        else if (b == 0x26 || b == 0x2E || b == 0x36 || b == 0x3E) { pos++; } // Segmentos ignorados em modo 64-bit.
        else if (b == 0xF0) { pfx_lock = true; pos++; }
        else if (b == 0xF2) { pfx_f2 = true; pos++; }
        else if (b == 0xF3) { pfx_f3 = true; pos++; }
        else break;
    }
    if (pos >= max_len) {
        return insn;
    }

    bool rex_w = false;
    bool rex_r = false;
    bool rex_x = false;
    bool rex_b = false;
    bool rex_present = false;

    if (code[pos] >= 0x40 && code[pos] <= 0x4F) {
        rex_present = true;
        rex_w = (code[pos] & 0x08) != 0;
        rex_r = (code[pos] & 0x04) != 0;
        rex_x = (code[pos] & 0x02) != 0;
        rex_b = (code[pos] & 0x01) != 0;
        pos++;
        if (pos >= max_len) {
            return insn;
        }
    }

    const uint8_t op = code[pos++];

    // OR AL, imm8 (accumulator encoding, without ModRM).
    if (op == 0x0C && pos < max_len) {
        insn.kind = OpKind::AluByteRegImm;
        insn.dst_reg = 0;
        insn.imm = code[pos++];
        insn.scale = 1; // The byte ALU emitter uses 1 for OR.
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "or al";
        return insn;
    }

    // TEST AL, imm8 (the accumulator encoding has no ModRM).
    if (op == 0xA8 && pos < max_len) {
        insn.kind = OpKind::TestRegImm8;
        insn.dst_reg = 0;
        insn.imm = code[pos++];
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "test al";
        return insn;
    }

    // TEST AX/EAX/RAX, imm16/imm32. REX.W selects 64-bit over 66h.
    if (op == 0xA9) {
        const size_t immediate_size = (!rex_w && pfx_66) ? 2 : 4;
        if (max_len - pos < immediate_size) return insn;
        uint32_t immediate = 0;
        std::memcpy(&immediate, code + pos, immediate_size);
        pos += immediate_size;
        insn.kind = OpKind::TestRegImm;
        insn.dst_reg = 0;
        insn.is_64bit = rex_w;
        insn.is_16bit = !rex_w && pfx_66;
        insn.imm = rex_w ? static_cast<int32_t>(immediate) : static_cast<int64_t>(immediate);
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "test rax" : (pfx_66 ? "test ax" : "test eax");
        return insn;
    }

    // CMP r/m8, r8 ou CMP r8, r/m8, com operandos em registradores.
    if ((op == 0x38 || op == 0x3A) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        if ((modrm >> 6) != 3) return insn;
        const uint8_t reg_code = (modrm >> 3) & 7, rm_code = modrm & 7;
        const uint8_t reg = rex_present ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
                                        : static_cast<uint8_t>(reg_code & 3);
        const uint8_t rm = rex_present ? static_cast<uint8_t>(rm_code | (rex_b ? 8 : 0))
                                       : static_cast<uint8_t>(rm_code & 3);
        const bool reg_high = !rex_present && reg_code >= 4, rm_high = !rex_present && rm_code >= 4;
        const bool reverse = op == 0x3A;
        insn.kind = OpKind::CmpByteRegReg;
        insn.dst_reg = reverse ? reg : rm;
        insn.src_reg = reverse ? rm : reg;
        insn.dst_byte_high = reverse ? reg_high : rm_high;
        insn.src_byte_high = reverse ? rm_high : reg_high;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "cmp";
        return insn;
    }

    // CMP AL, imm8.
    if (op == 0x3C && pos < max_len) {
        insn.kind = OpKind::CmpRegImm8;
        insn.dst_reg = 0;
        insn.imm = code[pos++];
        insn.is_64bit = false;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "cmp";
        return insn;
    }

    // CMP accumulator, imm32 (0x3D); REX.W sign-extends the immediate to RAX.
    if (op == 0x3D && pos + 4 <= max_len) {
        insn.kind = OpKind::CmpRegImm32;
        insn.dst_reg = 0;
        insn.imm = read_i32(code + pos);
        insn.is_64bit = rex_w;
        pos += 4;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "cmp";
        return insn;
    }

    // ADD r/m8, r8 (0x00) and ADD r8, r/m8 (0x02).
    if ((op == 0x00 || op == 0x02) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg_code = (modrm >> 3) & 7;
        const uint8_t reg = rex_present
            ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
            : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        const uint8_t rm_byte_reg = rex_present ? rm : static_cast<uint8_t>((modrm & 7) >= 4 ? (modrm & 7) - 4 : (modrm & 7));
        const bool reg_high = !rex_present && reg_code >= 4;
        const bool rm_high = !rex_present && (modrm & 7) >= 4;
        if (mod == 3) {
            const bool rm_to_reg = op == 0x02;
            insn.kind = OpKind::AddByteRegReg;
            insn.dst_reg = rm_to_reg ? reg : rm_byte_reg;
            insn.src_reg = rm_to_reg ? rm_byte_reg : reg;
            insn.dst_byte_high = rm_to_reg ? reg_high : rm_high;
            insn.src_byte_high = rm_to_reg ? rm_high : reg_high;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "add";
            return insn;
        }
        if (!(mod == 0 && (rm & 7) == 5)) {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.dst_reg = op == 0x02 ? reg : mem.base;
            insn.src_reg = op == 0x02 ? mem.base : reg;
            insn.dst_byte_high = op == 0x02 && reg_high;
            insn.src_byte_high = op == 0x00 && reg_high;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.kind = op == 0x02 ? OpKind::AddByteRegMem : OpKind::AddByteMemReg;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "add";
            return insn;
        }
    }

    // TEST r/m8, r8 (0x84).
    if (op == 0x84 && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg_code = (modrm >> 3) & 7;
        const uint8_t reg = rex_present
            ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
            : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
        insn.src_reg = reg;
        insn.src_byte_high = !rex_present && reg_code >= 4;
        insn.raw_mnemonic = "test";
        if (mod == 3) {
            const uint8_t rm_code = modrm & 7;
            insn.kind = OpKind::TestByteRegReg;
            insn.dst_reg = rex_present
                ? static_cast<uint8_t>(rm_code | (rex_b ? 8 : 0))
                : static_cast<uint8_t>(rm_code >= 4 ? rm_code - 4 : rm_code);
            insn.dst_byte_high = !rex_present && rm_code >= 4;
        } else {
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            insn.kind = OpKind::TestByteMemReg;
            if (mod == 0 && (rm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.mem_index = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
                insn.imm = mem.disp;
            }
        }
        insn.length = static_cast<uint8_t>(pos);
        return insn;
    }

    // AND r/m8, r8 (0x20) and AND r8, r/m8 (0x22).
    // SUB r/m8, r8 (0x28), including extended byte registers.
    if (op == 0x28 && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        if (mod == 3) {
            const uint8_t reg_code = (modrm >> 3) & 7;
            const uint8_t rm_code = modrm & 7;
            insn.kind = OpKind::SubByteRegReg;
            insn.dst_reg = rex_present ? static_cast<uint8_t>(rm_code | (rex_b ? 8 : 0))
                : static_cast<uint8_t>(rm_code >= 4 ? rm_code - 4 : rm_code);
            insn.src_reg = rex_present ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
                : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
            insn.dst_byte_high = !rex_present && rm_code >= 4;
            insn.src_byte_high = !rex_present && reg_code >= 4;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "sub";
            return insn;
        }
    }

    // AND r/m8, r8 (0x20) and AND r8, r/m8 (0x22).
    if ((op == 0x20 || op == 0x22) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg_code = (modrm >> 3) & 7;
        const uint8_t reg = rex_present
            ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
            : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        const uint8_t rm_byte_reg = rex_present ? rm : static_cast<uint8_t>((modrm & 7) >= 4 ? (modrm & 7) - 4 : (modrm & 7));
        const bool reg_high = !rex_present && reg_code >= 4;
        const bool rm_high = !rex_present && (modrm & 7) >= 4;
        const bool rm_to_reg = op == 0x22;
        if (mod == 3) {
            insn.kind = OpKind::AndByteRegReg;
            insn.dst_reg = rm_to_reg ? reg : rm_byte_reg;
            insn.src_reg = rm_to_reg ? rm_byte_reg : reg;
            insn.dst_byte_high = rm_to_reg ? reg_high : rm_high;
            insn.src_byte_high = rm_to_reg ? rm_high : reg_high;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "and";
            return insn;
        }
        if (mod == 0 && (modrm & 7) == 5) {
            if (pos + 4 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.dst_reg = reg;
            insn.dst_byte_high = reg_high;
            insn.kind = rm_to_reg ? OpKind::AndByteRegRipMem : OpKind::AndByteRipMemReg;
        } else {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.dst_reg = rm_to_reg ? reg : mem.base;
            insn.src_reg = rm_to_reg ? mem.base : reg;
            insn.dst_byte_high = rm_to_reg && reg_high;
            insn.src_byte_high = !rm_to_reg && reg_high;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.kind = rm_to_reg ? OpKind::AndByteRegMem : OpKind::AndByteMemReg;
        }
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "and";
        return insn;
    }

    // OR r/m8, r8 (0x08) and OR r8, r/m8 (0x0A).
    if ((op == 0x08 || op == 0x0A) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg_code = (modrm >> 3) & 7;
        const uint8_t reg = rex_present
            ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
            : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        const uint8_t rm_byte_reg = rex_present ? rm : static_cast<uint8_t>((modrm & 7) >= 4 ? (modrm & 7) - 4 : (modrm & 7));
        const bool reg_high = !rex_present && reg_code >= 4;
        const bool rm_high = !rex_present && (modrm & 7) >= 4;
        const bool rm_to_reg = op == 0x0A;
        if (mod == 3) {
            insn.kind = OpKind::OrByteRegReg;
            insn.dst_reg = rm_to_reg ? reg : rm_byte_reg;
            insn.src_reg = rm_to_reg ? rm_byte_reg : reg;
            insn.dst_byte_high = rm_to_reg ? reg_high : rm_high;
            insn.src_byte_high = rm_to_reg ? rm_high : reg_high;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "or";
            return insn;
        }
        if (mod == 0 && (modrm & 7) == 5) {
            if (pos + 4 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.dst_reg = reg;
            insn.dst_byte_high = reg_high;
            insn.kind = rm_to_reg ? OpKind::OrByteRegRipMem : OpKind::OrByteRipMemReg;
        } else {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.dst_reg = rm_to_reg ? reg : mem.base;
            insn.src_reg = rm_to_reg ? mem.base : reg;
            insn.dst_byte_high = rm_to_reg && reg_high;
            insn.src_byte_high = !rm_to_reg && reg_high;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.kind = rm_to_reg ? OpKind::OrByteRegMem : OpKind::OrByteMemReg;
        }
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "or";
        return insn;
    }

    // XOR r/m8, r8 and XOR r8, r/m8, including register forms.
    if ((op == 0x30 || op == 0x32) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        if (mod == 3) {
            const uint8_t reg_code = (modrm >> 3) & 7;
            const uint8_t reg = rex_present ? static_cast<uint8_t>(reg_code | (rex_r ? 8 : 0))
                                            : static_cast<uint8_t>(reg_code >= 4 ? reg_code - 4 : reg_code);
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            const uint8_t rm_byte = rex_present ? rm
                : static_cast<uint8_t>((modrm & 7) >= 4 ? (modrm & 7) - 4 : (modrm & 7));
            insn.kind = OpKind::XorByteRegReg;
            insn.dst_reg = op == 0x32 ? reg : rm_byte;
            insn.src_reg = op == 0x32 ? rm_byte : reg;
            insn.dst_byte_high = !rex_present && (op == 0x32 ? reg_code >= 4 : (modrm & 7) >= 4);
            insn.src_byte_high = !rex_present && (op == 0x32 ? (modrm & 7) >= 4 : reg_code >= 4);
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "xor";
            return insn;
        }
    }

    // Prefixos VEX 2-byte (0xC5) e 3-byte (0xC4) para AVX/AVX2 (Meta 87)
    if ((op == 0xC4 || op == 0xC5) && !pfx_66 && !pfx_f2 && !pfx_f3 && !rex_w && !rex_r && !rex_x && !rex_b) {
        bool vex_r = false;
        bool vex_x = false;
        bool vex_b = false;
        bool vex_w = false;
        uint8_t vex_vvvv = 0;
        uint8_t vex_pp = 0;
        uint8_t vex_mmmmm = 1;
        if (op == 0xC5) {
            if (pos + 2 > max_len) return insn;
            const uint8_t b1 = code[pos++];
            vex_r = (b1 & 0x80) == 0;
            vex_vvvv = static_cast<uint8_t>((~b1 >> 3) & 0x0F);
            vex_pp = static_cast<uint8_t>(b1 & 0x03);
        } else {
            if (pos + 3 > max_len) return insn;
            const uint8_t b1 = code[pos++];
            const uint8_t b2 = code[pos++];
            vex_r = (b1 & 0x80) == 0;
            vex_x = (b1 & 0x40) == 0;
            vex_b = (b1 & 0x20) == 0;
            vex_mmmmm = static_cast<uint8_t>(b1 & 0x1F);
            vex_w = (b2 & 0x80) != 0;
            vex_vvvv = static_cast<uint8_t>((~b2 >> 3) & 0x0F);
            vex_pp = static_cast<uint8_t>(b2 & 0x03);
        }
        const uint8_t vop = code[pos++];
        const bool vex_wide = (code[pos - 2] & 4) != 0;
        // VROUNDSS/VROUNDSD xmm, xmm, xmm/m32 or xmm/m64, imm8 (VEX.0F3A.0A/0B).
        if (vex_mmmmm == 3 && vex_pp == 1 && (vop == 0x0A || vop == 0x0B) && !vex_wide &&
            pos + 2 <= max_len) {
            const bool is_sd = vop == 0x0B;
            const uint8_t modrm = code[pos++];
            const uint8_t mod = static_cast<uint8_t>(modrm >> 6);
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            if (mod == 3) {
                insn.kind = is_sd ? OpKind::VexRoundScalarSdReg : OpKind::VexRoundScalarSsReg;
                insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            } else {
                const uint8_t rm = static_cast<uint8_t>(modrm & 7);
                if (mod == 0 && rm == 5 && !vex_b) {
                    if (pos + 5 > max_len) return DecodedInsn{};
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.kind = is_sd ? OpKind::VexRoundScalarSdMem : OpKind::VexRoundScalarSsMem;
                    insn.src_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos + 1) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                    if (!mem.ok) return DecodedInsn{};
                    insn.kind = is_sd ? OpKind::VexRoundScalarSdMem : OpKind::VexRoundScalarSsMem;
                    insn.src_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
            }
            insn.imm = code[pos++];
            insn.is_64bit = is_sd;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = is_sd ? "vroundsd" : "vroundss";
            return insn;
        }
        // AVX2 integer operations used by initialization code.
        const int int_op = vex_mmmmm == 2 && vex_pp == 1 && vop == 0x22 ? 1 :
                           vex_mmmmm == 2 && vex_pp == 1 && vop == 0x59 ? 2 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0x76 ? 3 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xD4 ? 4 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xFB ? 5 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xEF ? 6 :
                           vex_mmmmm == 2 && vex_pp == 1 && vop == 0x00 ? 7 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xFC ? 8 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0x6C ? 9 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xDE ? 10 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0x74 ? 11 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xEB ? 12 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0x64 ? 13 :
                           vex_mmmmm == 1 && vex_pp == 1 && vop == 0xDB ? 14 : 0;
        const int unpack_op = !vex_wide && vex_mmmmm == 1 && vex_pp == 1 && vop == 0x62 ? 1 :
                              !vex_wide && vex_mmmmm == 1 && vex_pp == 1 && vop == 0x6A ? 2 : 0;
        if ((((vex_wide || int_op >= 3 || int_op == 1) && int_op) || unpack_op) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.src_reg = rm; insn.scale = vex_vvvv; insn.imm = int_op;
            if (mod == 3) insn.index_reg = 0xFE;
            else if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return DecodedInsn{};
                const int32_t disp = read_i32(code + pos); pos += 4;
                insn.index_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                if (!mem.ok) return DecodedInsn{};
                insn.index_reg = mem.base; insn.mem_index = mem.index;
                insn.mem_scale = mem.scale; insn.mem_disp = mem.disp;
            }
            insn.kind = unpack_op == 1 ? OpKind::VexUnpackLowDword
                : unpack_op == 2 ? OpKind::VexUnpackHighDword
                : (vex_wide ? OpKind::VexInt256 : OpKind::VexInt128);
            if (unpack_op) insn.imm = 15;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "avx2_integer";
            return insn;
        }
        // VEX memory moves of a 64-bit half or integer scalar.
        if (vex_mmmmm == 1 && pos < max_len && (code[pos] >> 6) != 3 &&
            ((vex_pp == 0 && (vop == 0x12 || vop == 0x16) && !vex_wide) ||
             (vex_pp == 1 && vop == 0x6E && vex_vvvv == 0) ||
             (vex_pp == 2 && vop == 0x7E && !vex_wide && vex_vvvv == 0))) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.scale = vop;
            insn.src_reg = vex_vvvv;
            insn.is_64bit = vex_w || vop == 0x7E;
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos); pos += 4;
                insn.index_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                if (!mem.ok) return insn;
                insn.index_reg = mem.base; insn.mem_index = mem.index;
                insn.mem_scale = mem.scale; insn.mem_disp = mem.disp;
            }
            insn.kind = (vop == 0x6E || vop == 0x7E) ? OpKind::VexMovIntLoad : OpKind::VexHalfPsLoad;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = vop == 0x6E ? "vmovd" : (vop == 0x16 ? "vmovhps" : "vmovlps");
            return insn;
        }
        // VPSLLW/VPSRLW/VPSRAW xmm/ymm, xmm/ymm, imm8.
        if (vex_mmmmm == 1 && vex_pp == 1 && vop == 0x71 && pos + 2 <= max_len &&
            (code[pos] >> 6) == 3) {
            const uint8_t modrm = code[pos++];
            const uint8_t subop = (modrm >> 3) & 7;
            if (subop == 2 || subop == 4 || subop == 6) {
                insn.kind = OpKind::VexShiftWordImm;
                insn.dst_reg = vex_vvvv;
                insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
                insn.scale = subop; insn.imm = code[pos++]; insn.is_64bit = vex_wide;
                insn.length = static_cast<uint8_t>(pos); insn.raw_mnemonic = "vpshiftw";
                return insn;
            }
        }
        // BEXTR r32/r64, r/m32/r/m64, r/m32. VEX.vvvv selects the control register.
        if (vex_mmmmm == 2 && vex_pp == 0 && vop == 0xF7 &&
            (code[pos - 2] & 4) == 0 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.is_64bit = vex_wide;
            if (mod == 3) {
                insn.kind = OpKind::VexBextrReg;
                insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            } else {
                if (mod == 0 && (modrm & 7) == 5) {
                    if (pos + 4 > max_len) return insn;
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.src_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, modrm & 7, vex_b, vex_x);
                    if (!mem.ok) return insn;
                    insn.src_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.kind = OpKind::VexBextrMem;
            }
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "bextr";
            return insn;
        }
        // ANDN r32/r64, r32/r64, r/m32/r/m64 (BMI1).
        if (vex_mmmmm == 2 && vex_pp == 0 && vop == 0xF2 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.is_64bit = vex_w;
            if (mod == 3) {
                insn.kind = OpKind::VexAndnReg;
                insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            } else if (mod == 0 && (modrm & 7) == 5 && !vex_b) {
                if (pos + 4 > max_len) return DecodedInsn{};
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::VexAndnMem;
                insn.src_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const auto mem = parse_mem_operand(code, max_len, pos, mod,
                                                   static_cast<uint8_t>(modrm & 7), vex_b, vex_x);
                if (!mem.ok) return DecodedInsn{};
                insn.kind = OpKind::VexAndnMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
                insn.imm = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "andn";
            return insn;
        }
        // VPEXTRB r32/m8, xmm, imm8.
        if (vex_mmmmm == 3 && vex_pp == 1 && vop == 0x14 && vex_vvvv == 0 &&
            (code[pos - 2] & 4) == 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            insn.src_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            if (mod == 3) {
                insn.kind = OpKind::VexPextrbRegImm;
                insn.dst_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            } else {
                if (mod == 0 && (modrm & 7) == 5) {
                    if (pos + 5 > max_len) return insn;
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.index_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos + 1) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, modrm & 7, vex_b, vex_x);
                    if (!mem.ok || pos >= max_len) return insn;
                    insn.index_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.kind = OpKind::VexPextrbMemImm;
            }
            if (pos >= max_len) return insn;
            insn.imm = code[pos++];
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vpextrb";
            return insn;
        }
        // VEXTRACTPS r32/m32, xmm, imm8.
        if (vex_mmmmm == 3 && vex_pp == 1 && vop == 0x17 && vex_vvvv == 0 &&
            (code[pos - 2] & 4) == 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.src_reg = reg;
            if (mod == 3) {
                insn.kind = OpKind::VexExtractpsReg;
                insn.dst_reg = rm;
            } else {
                if (mod == 0 && (modrm & 7) == 5) {
                    if (pos + 5 > max_len) return insn;
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.index_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos + 1) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                    if (!mem.ok || pos >= max_len) return insn;
                    insn.index_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.kind = OpKind::VexExtractpsMem;
            }
            insn.imm = code[pos++] & 3;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vextractps";
            return insn;
        }
        // VMOVD/VMOVQ between a general register and XMM (VEX.L=0).
        if (vex_mmmmm == 1 && vex_pp == 1 && (code[pos - 2] & 4) == 0 &&
            vex_vvvv == 0 && (vop == 0x6E || vop == 0x7E) && pos < max_len) {
            const uint8_t modrm = code[pos];
            if ((modrm >> 6) == 3) {
                ++pos;
                const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
                const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
                insn.kind = vop == 0x6E ? OpKind::VexMovqXmmReg : OpKind::VexMovqRegXmm;
                insn.dst_reg = vop == 0x6E ? reg : rm;
                insn.src_reg = vop == 0x6E ? rm : reg;
                insn.is_64bit = vex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = vex_w ? "vmovq" : "vmovd";
                return insn;
            }
        }
        // VMOVDQA/VMOVDQU xmm, m128 and m128, xmm.
        if (vex_mmmmm == 1 && (vex_pp == 1 || vex_pp == 2) && vex_vvvv == 0 &&
            (code[pos - 2] & 4) == 0 && (vop == 0x6F || vop == 0x7F) && pos < max_len &&
            (code[pos] >> 6) != 3) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            if (vop == 0x6F) insn.dst_reg = reg; else insn.src_reg = reg;
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.index_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                if (!mem.ok) return insn;
                insn.index_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.kind = vop == 0x6F ? OpKind::VexXmmLoad : OpKind::VexXmmStore;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = vex_pp == 1 ? "vmovdqa" : "vmovdqu";
            return insn;
        }
        // VMOVUPS/UPD/APS/APD/DQA/DQU ymm.
        if (vex_mmmmm == 1 && (code[pos - 2] & 4) != 0 && pos < max_len &&
            ((vex_pp <= 1 && (vop == 0x10 || vop == 0x11 || vop == 0x28 || vop == 0x29)) ||
             ((vex_pp == 1 || vex_pp == 2) && (vop == 0x6F || vop == 0x7F)))) {
            const bool load = vop == 0x10 || vop == 0x28 || vop == 0x6F;
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            if (mod == 3) {
                insn.kind = OpKind::VexYmmMove;
                insn.dst_reg = load ? reg : rm;
                insn.src_reg = load ? rm : reg;
            } else {
                insn.kind = load ? OpKind::VexYmmLoad : OpKind::VexYmmStore;
                if (load) insn.dst_reg = reg; else insn.src_reg = reg;
                if (mod == 0 && (rm & 7) == 5) {
                    if (pos + 4 > max_len) { insn.kind = OpKind::Unknown; return insn; }
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.index_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                    if (!mem.ok) { insn.kind = OpKind::Unknown; return insn; }
                    insn.index_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
            }
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vmov_ymm";
            return insn;
        }
        // VSHUFPD xmm/ymm, xmm/ymm, xmm/ymm, imm8.
        if (vex_mmmmm == 1 && vex_pp == 1 && vop == 0xC6 && pos + 2 <= max_len) {
            const bool ymm = (code[pos - 2] & 4) != 0;
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexShufpdRegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.imm = code[pos++];
            insn.scale = ymm ? 32 : 16;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vshufpd";
            return insn;
        }
        // VINSERTF128 ymm, ymm, xmm, imm8.
        if (vex_mmmmm == 3 && vex_pp == 1 && vop == 0x18 &&
            (code[pos - 2] & 4) != 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexInsertf128RegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.imm = code[pos++] & 1;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vinsertf128";
            return insn;
        }
        // VINSERTPS xmm, xmm, xmm, imm8.
        if (vex_mmmmm == 3 && vex_pp == 1 && vop == 0x21 &&
            (code[pos - 2] & 4) == 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexInsertpsRegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.imm = code[pos++];
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vinsertps";
            return insn;
        }
        // VDPPS xmm, xmm, xmm, imm8.
        if (vex_mmmmm == 3 && vex_pp == 1 && vop == 0x40 &&
            (code[pos - 2] & 4) == 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexDppsRegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.imm = code[pos++];
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vdpps";
            return insn;
        }
        // VPSHUFD xmm/ymm, xmm/ymm, imm8.
        if (vex_mmmmm == 1 && vex_pp == 1 && vop == 0x70 &&
            vex_vvvv == 0 && pos + 2 <= max_len) {
            const bool wide = (code[pos - 2] & 4) != 0;
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexPshufdRegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.is_64bit = wide;
            insn.imm = code[pos++];
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vpshufd";
            return insn;
        }
        // VSHUFPS xmm, xmm, xmm, imm8.
        if (vex_mmmmm == 1 && vex_pp == 0 && vop == 0xC6 &&
            (code[pos - 2] & 4) == 0 && pos + 2 <= max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm >> 6) != 3) return insn;
            insn.kind = OpKind::VexShufpsRegImm;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.imm = code[pos++];
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vshufps";
            return insn;
        }
        // VSQRTPS xmm/ymm, xmm/ymm.
        if (vex_mmmmm == 1 && vex_pp == 0 && vop == 0x51 && vex_vvvv == 0 &&
            pos < max_len && (code[pos] >> 6) == 3) {
            const bool wide = (code[pos - 2] & 4) != 0;
            const uint8_t modrm = code[pos++];
            insn.kind = OpKind::VexSqrtpsReg;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.is_64bit = wide;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vsqrtps";
            return insn;
        }
        // VMOVLHPS xmm, xmm, xmm.
        if (vex_mmmmm == 1 && vex_pp == 0 && vop == 0x16 &&
            (code[pos - 2] & 4) == 0 && pos < max_len && (code[pos] >> 6) == 3) {
            const uint8_t modrm = code[pos++];
            insn.kind = OpKind::VexMovlhpsReg;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vmovlhps";
            return insn;
        }
        // VUNPCKLPS xmm/ymm, xmm/ymm, xmm/ymm.
        if (vex_mmmmm == 1 && vex_pp == 0 && vop == 0x14 &&
            pos < max_len && (code[pos] >> 6) == 3) {
            const bool wide = (code[pos - 2] & 4) != 0;
            const uint8_t modrm = code[pos++];
            insn.kind = OpKind::VexUnpcklpsReg;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.index_reg = vex_vvvv;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.is_64bit = wide;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vunpcklps";
            return insn;
        }
        // VBROADCASTSS xmm/ymm, xmm.
        // VBROADCASTF128 ymm, m128 (VEX.256.66.0F38 1A /r).
        if (vex_mmmmm == 2 && vex_pp == 1 && vop == 0x1A && vex_vvvv == 0 &&
            (code[pos - 2] & 4) != 0 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm & 0xC7) != 0x05 || pos + 4 > max_len) return insn;
            const int32_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::VexBroadcastF128RipRel;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.is_64bit = true;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vbroadcastf128";
            return insn;
        }
        // VBROADCASTSD ymm, m64 com operando RIP-relativo.
        if (vex_mmmmm == 2 && vex_pp == 1 && vop == 0x19 && vex_vvvv == 0 &&
            vex_wide && pos < max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm & 0xC7) != 0x05 || pos + 4 > max_len) return insn;
            const int32_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::VexBroadcastSdRipRel;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vbroadcastsd";
            return insn;
        }
        if (vex_mmmmm == 2 && vex_pp == 1 && (vop == 0x18 || vop == 0x58) && vex_vvvv == 0 &&
            pos < max_len && (code[pos] >> 6) == 3) {
            const bool wide = (code[pos - 2] & 4) != 0;
            const uint8_t modrm = code[pos++];
            insn.kind = OpKind::VexBroadcastSsReg;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            insn.is_64bit = wide;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vbroadcastss";
            return insn;
        }
        // VBROADCASTSS xmm, m32 with RIP-relative addressing.
        if (op == 0xC4 && vex_mmmmm == 2 && vex_pp == 1 && (vop == 0x18 || vop == 0x58) &&
            vex_vvvv == 0 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm & 0xC7) != 0x05 || pos + 4 > max_len) return insn;
            const int32_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::VexBroadcastSsRipRel;
            insn.is_64bit = vex_wide;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vbroadcastss";
            return insn;
        }
        if (vex_mmmmm == 1 && vop == 0x77 && vex_pp == 0) {
            insn.kind = OpKind::VexZeroUpper;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "vzeroupper";
            return insn;
        }
        if (vex_mmmmm == 1 && pos < max_len &&
            (vop == 0x10 || vop == 0x11 || vop == 0x12 || vop == 0x13 || vop == 0x14 || vop == 0x28 || vop == 0x29 ||
             vop == 0x2A || vop == 0x2C || vop == 0x2E || vop == 0x2F ||
             vop == 0x51 || vop == 0x54 || vop == 0x56 || vop == 0x57 ||
             vop == 0x58 || vop == 0x59 || vop == 0x5A || vop == 0x5C ||
             vop == 0x5D || vop == 0x5E || vop == 0x5F || vop == 0x6F || vop == 0x7F || vop == 0xEF)) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (vex_r ? 8 : 0));
            const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (vex_b ? 8 : 0));
            if (mod == 3 && (vop == 0x12 || vop == 0x13 || vop == 0x14)) return insn;
            const bool is_scalar_ss_sd = (vex_pp == 2 || vex_pp == 3);
            const bool is_sd = (vex_pp == 3);

            if (mod == 3) {
                insn.dst_reg = reg;
                insn.index_reg = vex_vvvv;
                insn.src_reg = rm;
                insn.is_64bit = vex_w;
                insn.length = static_cast<uint8_t>(pos);
                if ((vop == 0x58 || vop == 0x59 || vop == 0x5C || vop == 0x5E) &&
                    vex_pp <= 1 && (code[pos - 3] & 4) == 0) {
                    insn.kind = OpKind::VexPackedFloat3Op;
                    insn.scale = vop;
                    insn.is_64bit = vex_pp == 1;
                    insn.raw_mnemonic = "vpacked_float";
                    return insn;
                }
                if ((vop == 0x10 || vop == 0x28 || vop == 0x6F) && !is_scalar_ss_sd) {
                    insn.kind = OpKind::MovapsRegReg;
                    insn.raw_mnemonic = "vmovaps";
                    return insn;
                }
                if (vop == 0x10 && is_scalar_ss_sd) {
                    insn.kind = is_sd ? OpKind::MovsdRegReg : OpKind::MovssRegReg;
                    insn.raw_mnemonic = is_sd ? "vmovsd" : "vmovss";
                    return insn;
                }
                if (vop == 0x54 || vop == 0x56 || vop == 0x57 || (vop == 0xEF && vex_pp == 1)) {
                    if (reg == vex_vvvv && vex_vvvv == rm && (vop == 0x57 || vop == 0xEF)) {
                        insn.kind = OpKind::XorpsRegReg;
                        insn.raw_mnemonic = (vop == 0xEF) ? "vpxor" : "vxorps";
                    } else {
                        insn.kind = OpKind::VexBitwise3Op;
                        insn.scale = vop;
                        insn.raw_mnemonic = (vop == 0x54) ? "vandps" : ((vop == 0x56) ? "vorps" : ((vop == 0xEF) ? "vpxor" : "vxorps"));
                    }
                    return insn;
                }
                if ((vop == 0x58 || vop == 0x59 || vop == 0x5C || vop == 0x5D ||
                     vop == 0x5E || vop == 0x5F) && is_scalar_ss_sd) {
                    insn.kind = OpKind::VexScalarFloat3Op;
                    insn.scale = vop;
                    insn.is_64bit = is_sd;
                    const char* bm = (vop == 0x58) ? "vadd" : ((vop == 0x59) ? "vmul"
                        : ((vop == 0x5C) ? "vsub" : ((vop == 0x5D) ? "vmin"
                        : ((vop == 0x5E) ? "vdiv" : "vmax"))));
                    insn.raw_mnemonic = std::string(bm) + (is_sd ? "sd" : "ss");
                    return insn;
                }
                if ((vop == 0x2E || vop == 0x2F) && !is_scalar_ss_sd) {
                    insn.kind = (vex_pp == 1) ? OpKind::UcomisdXmmXmm : OpKind::UcomissXmmXmm;
                    insn.raw_mnemonic = (vop == 0x2E) ? ((vex_pp == 1) ? "vucomisd" : "vucomiss")
                                                      : ((vex_pp == 1) ? "vcomisd" : "vcomiss");
                    return insn;
                }
                if (vop == 0x2A && is_scalar_ss_sd) {
                    insn.kind = is_sd ? OpKind::Cvtsi2sdXmmReg : OpKind::Cvtsi2ssXmmReg;
                    insn.raw_mnemonic = is_sd ? "vcvtsi2sd" : "vcvtsi2ss";
                    return insn;
                }
                if (vop == 0x2C && is_scalar_ss_sd) {
                    insn.kind = is_sd ? OpKind::Cvttsd2siRegXmm : OpKind::Cvttss2siRegXmm;
                    insn.raw_mnemonic = is_sd ? "vcvttsd2si" : "vcvttss2si";
                    return insn;
                }
                if (vop == 0x51 && is_scalar_ss_sd) {
                    insn.kind = is_sd ? OpKind::SqrtsdXmmXmm : OpKind::SqrtssXmmXmm;
                    insn.raw_mnemonic = is_sd ? "vsqrtsd" : "vsqrtss";
                    return insn;
                }
                if (vop == 0x5A && is_scalar_ss_sd) {
                    insn.kind = is_sd ? OpKind::Cvtsd2ssXmmXmm : OpKind::Cvtss2sdXmmXmm;
                    insn.raw_mnemonic = is_sd ? "vcvtsd2ss" : "vcvtss2sd";
                    return insn;
                }
            } else if (mod == 0 && (rm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                const uint64_t taddr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                if (vex_pp == 0 && (vop == 0x54 || vop == 0x56 || vop == 0x57)) {
                    insn.kind = OpKind::VexBitwise3OpRipRel;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.scale = vop;
                    insn.is_64bit = vex_wide;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vbitwise";
                    return insn;
                }
                if ((vop == 0x12 && vex_pp == 3) || (vop == 0x14 && vex_pp == 1)) {
                    insn.kind = vop == 0x12 ? OpKind::VexMovddupRipRel : OpKind::VexUnpcklpdRipRel;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = vop == 0x12 ? "vmovddup" : "vunpcklpd";
                    return insn;
                }
                if ((vop == 0x58 || vop == 0x59 || vop == 0x5C || vop == 0x5E) &&
                    vex_pp <= 1 && (code[pos - 7] & 4) == 0) {
                    insn.kind = OpKind::VexPackedFloatRipRel;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.scale = vop;
                    insn.is_64bit = vex_pp == 1;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vpacked_float";
                    return insn;
                }
                if ((vop == 0x2E || vop == 0x2F) && vex_pp <= 1) {
                    insn.kind = OpKind::UcomiRipRel;
                    insn.dst_reg = reg;
                    insn.is_64bit = vex_pp == 1;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = vex_pp == 1 ? "vucomisd" : "vucomiss";
                    return insn;
                }
                if (vop == 0x13 && vex_pp == 0) {
                    insn.kind = OpKind::VexRipRelStore;
                    insn.src_reg = reg;
                    insn.scale = 8;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vmovlps";
                    return insn;
                }
                if (vop == 0x11 || vop == 0x29 || vop == 0x7F) {
                    insn.kind = OpKind::VexRipRelStore;
                    insn.src_reg = reg;
                    insn.scale = (vop == 0x11 && is_scalar_ss_sd) ? (is_sd ? 8 : 4)
                        : (vex_wide ? 32 : 16);
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vmov";
                    return insn;
                }
                if (vop == 0x10 && is_scalar_ss_sd) {
                    insn.kind = OpKind::VexRipRelLoad;
                    insn.dst_reg = reg;
                    insn.scale = is_sd ? 8 : 4;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = is_sd ? "vmovsd" : "vmovss";
                    return insn;
                }
                if ((vop == 0x10 || vop == 0x28 || vop == 0x6F) && !is_scalar_ss_sd) {
                    insn.kind = OpKind::VexRipRelLoad;
                    insn.dst_reg = reg;
                    insn.scale = 16;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vmov";
                    return insn;
                }
                if ((vop == 0x58 || vop == 0x59 || vop == 0x5C || vop == 0x5D ||
                     vop == 0x5E || vop == 0x5F) && is_scalar_ss_sd) {
                    insn.kind = OpKind::VexRipRelFloatOp;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.scale = vop;
                    insn.is_64bit = is_sd;
                    insn.target_addr = taddr;
                    insn.length = static_cast<uint8_t>(pos);
                    const char* bm = (vop == 0x58) ? "vadd" : ((vop == 0x59) ? "vmul"
                        : ((vop == 0x5C) ? "vsub" : ((vop == 0x5D) ? "vmin"
                        : ((vop == 0x5E) ? "vdiv" : "vmax"))));
                    insn.raw_mnemonic = std::string(bm) + (is_sd ? "sd" : "ss");
                    return insn;
                }
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, vex_b, vex_x);
                if (!mem.ok) return insn;
                const uint8_t base_reg = mem.base;
                const int64_t disp = mem.disp;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                if (vex_pp == 0 && (vop == 0x54 || vop == 0x56 || vop == 0x57)) {
                    insn.kind = OpKind::VexBitwise3OpMem;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.src_reg = base_reg;
                    insn.mem_disp = disp;
                    insn.scale = vop;
                    insn.is_64bit = vex_wide;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vbitwise";
                    return insn;
                }
                if ((vop == 0x10 || vop == 0x11) && is_scalar_ss_sd) {
                    const bool is_load = (vop == 0x10);
                    insn.kind = is_sd
                        ? (is_load ? OpKind::MovsdXmmMem : OpKind::MovsdMemXmm)
                        : (is_load ? OpKind::MovssXmmMem : OpKind::MovssMemXmm);
                    insn.dst_reg = is_load ? reg : base_reg;
                    insn.src_reg = is_load ? base_reg : reg;
                    insn.imm = disp;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = is_sd ? "vmovsd" : "vmovss";
                    return insn;
                }
                if ((vop == 0x10 || vop == 0x11 || vop == 0x28 || vop == 0x29 || vop == 0x6F || vop == 0x7F) && !is_scalar_ss_sd) {
                    const bool is_load = (vop == 0x10 || vop == 0x28 || vop == 0x6F);
                    insn.kind = is_load ? OpKind::MovXmm128Mem : OpKind::MovMemXmm128;
                    insn.dst_reg = is_load ? reg : base_reg;
                    insn.src_reg = is_load ? base_reg : reg;
                    insn.imm = disp;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "vmov";
                    return insn;
                }
                if ((vop == 0x58 || vop == 0x59 || vop == 0x5C || vop == 0x5D ||
                     vop == 0x5E || vop == 0x5F) && is_scalar_ss_sd) {
                    insn.kind = OpKind::VexScalarFloat3OpMem;
                    insn.dst_reg = reg;
                    insn.index_reg = vex_vvvv;
                    insn.src_reg = base_reg;
                    insn.mem_disp = disp;
                    insn.scale = vop;
                    insn.is_64bit = is_sd;
                    insn.length = static_cast<uint8_t>(pos);
                    const char* bm = (vop == 0x58) ? "vadd" : ((vop == 0x59) ? "vmul"
                        : ((vop == 0x5C) ? "vsub" : ((vop == 0x5D) ? "vmin"
                        : ((vop == 0x5E) ? "vdiv" : "vmax"))));
                    insn.raw_mnemonic = std::string(bm) + (is_sd ? "sd" : "ss");
                    return insn;
                }
                if (vop == 0x2E && !is_scalar_ss_sd) {
                    insn.kind = OpKind::UcomiMem;
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.imm = disp;
                    insn.is_64bit = (vex_pp == 1);
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = (vex_pp == 1) ? "vucomisd" : "vucomiss";
                    return insn;
                }
                if (vop == 0x2A && is_scalar_ss_sd) {
                    insn.kind = OpKind::Cvtsi2fpMem;
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.imm = disp;
                    insn.is_64bit = is_sd;
                    insn.scale = vex_w ? 8 : 4;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = is_sd ? "vcvtsi2sd" : "vcvtsi2ss";
                    return insn;
                }
                if (vop == 0x51 && is_scalar_ss_sd) {
                    insn.kind = OpKind::SqrtScalarMem;
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.imm = disp;
                    insn.is_64bit = is_sd;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = is_sd ? "vsqrtsd" : "vsqrtss";
                    return insn;
                }
            }
        }
        // Unsupported VEX instructions must remain visible to the CFG.
        insn.kind = OpKind::Unknown;
        insn.length = 1;
        insn.raw_mnemonic = "db";
        return insn;
    }

    if (op == 0x34 && pos < max_len) {
        insn.kind = OpKind::XorByteRegImm;
        insn.dst_reg = 0; insn.imm = code[pos++];
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "xor";
        return insn;
    }
    if (op == 0x24 && pos < max_len) {
        insn.kind = OpKind::AndByteRegImm;
        insn.dst_reg = 0; insn.imm = code[pos++];
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "and";
        return insn;
    }
    if (op == 0x90) {
        insn.kind = OpKind::Nop;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "nop";
        return insn;
    }
    if (op >= 0x91 && op <= 0x97) {
        insn.kind = OpKind::XchgRegReg;
        insn.dst_reg = 0; // rax/eax
        insn.src_reg = static_cast<uint8_t>((op - 0x90) | (rex_b ? 8 : 0));
        insn.is_64bit = rex_w;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "xchg";
        return insn;
    }
    if (op == 0x87 && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if (mod == 3) {
            insn.kind = OpKind::XchgRegReg;
            insn.dst_reg = rm;
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "xchg";
            return insn;
        }
        if (!(mod == 0 && (rm & 7) == 5)) {
            uint8_t base_reg = rm;
            if ((rm & 7) == 4) {
                if (pos >= max_len) return insn;
                base_reg = static_cast<uint8_t>((code[pos++] & 7) | (rex_b ? 8 : 0));
            }
            int64_t disp = 0;
            if (mod == 1) {
                if (pos + 1 > max_len) return insn;
                disp = static_cast<int8_t>(code[pos++]);
            } else if (mod == 2) {
                if (pos + 4 > max_len) return insn;
                disp = read_i32(code + pos);
                pos += 4;
            }
            insn.kind = OpKind::XchgMemReg;
            insn.dst_reg = base_reg;
            insn.src_reg = reg;
            insn.mem_disp = disp;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "xchg";
            return insn;
        }
        pos--;
    }
    if (op == 0xC3) {
        insn.kind = OpKind::Ret;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "ret";
        return insn;
    }
    if (op == 0xCC) {
        insn.kind = OpKind::Int3;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "int3";
        return insn;
    }
    if (op == 0x98) {
        insn.kind = OpKind::CbwCwdeCdqe;
        insn.is_64bit = rex_w;
        insn.scale = rex_w ? 8 : (pfx_66 ? 2 : 4);
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "cdqe" : (pfx_66 ? "cbw" : "cwde");
        return insn;
    }
    if (op == 0x99) {
        insn.kind = OpKind::CdqCqo;
        insn.is_64bit = rex_w;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "cqo" : "cdq";
        return insn;
    }
    if (op == 0x9C && !pfx_66) {
        insn.kind = OpKind::PushFlags;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "pushfq";
        return insn;
    }
    if (pfx_f3 && (op == 0xA4 || op == 0xA5 || op == 0xAA || op == 0xAB)) {
        const bool is_movs = (op == 0xA4 || op == 0xA5);
        const bool is_byte = (op == 0xA4 || op == 0xAA);
        const uint8_t step = is_byte ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
        const char* suffix = (step == 1) ? "b" : (step == 2 ? "w" : (step == 4 ? "d" : "q"));
        insn.kind = is_movs ? OpKind::RepMovs : OpKind::RepStos;
        insn.imm = step;
        insn.is_64bit = (step == 8);
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = std::string(is_movs ? "rep movs" : "rep stos") + suffix;
        return insn;
    }
    if (op >= 0x50 && op <= 0x57) {
        insn.kind = OpKind::PushReg;
        insn.dst_reg = static_cast<uint8_t>((op - 0x50) | (rex_b ? 8 : 0));
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "push " + reg_name(insn.dst_reg);
        return insn;
    }
    if (op >= 0x58 && op <= 0x5F) {
        insn.kind = OpKind::PopReg;
        insn.dst_reg = static_cast<uint8_t>((op - 0x58) | (rex_b ? 8 : 0));
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "pop " + reg_name(insn.dst_reg);
        return insn;
    }

    if (op >= 0xB0 && op <= 0xB7 && pos < max_len) {
        const uint8_t reg_code = static_cast<uint8_t>(op - 0xB0);
        insn.kind = OpKind::MovRegImm8;
        insn.dst_byte_high = !rex_present && reg_code >= 4;
        insn.dst_reg = static_cast<uint8_t>(!rex_present && reg_code >= 4
            ? reg_code - 4 : (reg_code | (rex_b ? 8 : 0)));
        insn.imm = code[pos++];
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "mov r8, imm8";
        return insn;
    }

    if (op >= 0xB8 && op <= 0xBF) {
        const uint8_t reg = static_cast<uint8_t>((op - 0xB8) | (rex_b ? 8 : 0));
        if (rex_w && pos + 8 <= max_len) {
            insn.kind = OpKind::MovRegImm64;
            insn.dst_reg = reg;
            insn.imm = read_i64(code + pos);
            pos += 8;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov " + reg_name(reg) + ", imm64";
            return insn;
        }
        if (!rex_w && pos + 4 <= max_len) {
            insn.kind = OpKind::MovRegImm32;
            insn.dst_reg = reg;
            insn.is_64bit = false;
            insn.imm = static_cast<uint32_t>(read_i32(code + pos));
            pos += 4;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov " + reg_name(reg) + ", imm32";
            return insn;
        }
    }

    // LEA r64, [rip + disp32] ou [base + disp8/disp32]
    if (op == 0x8D && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));

        if ((modrm & 0xC7) == 0x05 && pos + 4 <= max_len) {
            const int32_t disp = read_i32(code + pos);
            pos += 4;
            insn.is_64bit = rex_w;
            insn.kind = OpKind::LeaRegRipRel;
            insn.dst_reg = reg;
            insn.length = static_cast<uint8_t>(pos);
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.raw_mnemonic = "lea " + reg_name(reg) + ", [rip+disp32]";
            return insn;
        }
        if (mod == 0 || mod == 1 || mod == 2) {
            if (mod == 0 && (rm & 7) == 5) {
                pos--;
                goto after_lea;
            }
            uint8_t base_reg = rm;
            bool has_index = false;
            bool has_sib = false;
            uint8_t index_reg = 4;
            uint8_t scale = 1;
            int64_t disp = 0;
            if ((rm & 7) == 4) {
                has_sib = true;
                if (pos >= max_len) return insn;
                const uint8_t sib = code[pos++];
                const bool no_base = mod == 0 && (sib & 7) == 5;
                base_reg = no_base ? 0xFF : static_cast<uint8_t>((sib & 7) | (rex_b ? 8 : 0));
                if (no_base) {
                    if (pos + 4 > max_len) return insn;
                    disp = read_i32(code + pos);
                    pos += 4;
                }
                const uint8_t idx = static_cast<uint8_t>(((sib >> 3) & 7) | (rex_x ? 8 : 0));
                if (idx != 4) {
                    has_index = true;
                    index_reg = idx;
                    scale = static_cast<uint8_t>(1u << ((sib >> 6) & 3));
                }
            }
            if (mod == 1) {
                if (pos + 1 > max_len) return insn;
                disp = static_cast<int8_t>(code[pos++]);
            } else if (mod == 2) {
                if (pos + 4 > max_len) return insn;
                disp = read_i32(code + pos);
                pos += 4;
            }
            insn.is_64bit = rex_w;
            insn.kind = (has_index || (has_sib && base_reg == 0xFF))
                ? OpKind::LeaRegSib : OpKind::LeaRegBaseDisp;
            insn.dst_reg = reg;
            insn.src_reg = base_reg;
            insn.index_reg = index_reg;
            insn.scale = scale;
            insn.imm = disp;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "lea";
            return insn;
        }
        pos--;
    }
after_lea:

    // MOV r/m16, Sreg (0x8C /r).
    if (op == 0x8C && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t segment = (modrm >> 3) & 7;
        const uint8_t rm = modrm & 7;
        if (mod != 3 && segment < 6) {
            insn.kind = OpKind::MovSegMem;
            insn.src_reg = segment;
            if (mod == 0 && rm == 5) {
                if (pos + 4 > max_len) return DecodedInsn{};
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.dst_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return DecodedInsn{};
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov [mem16], sreg";
            return insn;
        }
        pos--;
    }

    // MOV r/m, r (0x88/0x89) and MOV r, r/m (0x8A/0x8B)
    if ((op == 0x88 || op == 0x89 || op == 0x8A || op == 0x8B) && pos < max_len) {
        if (pfx_fs && op == 0x8B && max_len - pos >= 6 &&
            code[pos] == 0x04 && code[pos + 1] == 0x25 && read_i32(code + pos + 2) == 0) {
            const uint8_t modrm = code[pos];
            insn.kind = OpKind::MovRegFsZero;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            insn.is_64bit = rex_w;
            pos += 6;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov fs:[0]";
            return insn;
        }
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));

        if (mod == 3 && (op == 0x88 || op == 0x89 || op == 0x8A || op == 0x8B)) {
            const bool is_byte = op == 0x88 || op == 0x8A;
            insn.kind = is_byte ? OpKind::MovRegReg8 : OpKind::MovRegReg;
            insn.is_64bit = rex_w && !is_byte;
            insn.dst_reg = (op == 0x88 || op == 0x89) ? rm : reg;
            insn.src_reg = (op == 0x88 || op == 0x89) ? reg : rm;
            if (is_byte && !rex_present) {
                if (insn.dst_reg >= 4 && insn.dst_reg <= 7) {
                    insn.dst_reg = static_cast<uint8_t>(insn.dst_reg - 4);
                    insn.dst_byte_high = true;
                }
                if (insn.src_reg >= 4 && insn.src_reg <= 7) {
                    insn.src_reg = static_cast<uint8_t>(insn.src_reg - 4);
                    insn.src_byte_high = true;
                }
            }
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov";
            return insn;
        }

        if (mod == 0 || mod == 1 || mod == 2) {
            if (mod == 0 && (modrm & 7) == 5 &&
                (op == 0x88 || op == 0x89 || op == 0x8A || op == 0x8B)) {
                if (pos + 4 > max_len) return insn;
                const int64_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = op == 0x8B ? OpKind::MovRegRipMem
                    : op == 0x8A ? OpKind::MovByteRegRipMem : OpKind::MovRipMemReg;
                insn.dst_reg = reg;
                if (op == 0x8A && !rex_present && reg >= 4 && reg <= 7) {
                    insn.dst_reg = static_cast<uint8_t>(reg - 4);
                    insn.dst_byte_high = true;
                }
                if (op == 0x88 && !rex_present && reg >= 4 && reg <= 7) {
                    insn.dst_reg = static_cast<uint8_t>(reg - 4);
                    insn.src_byte_high = true;
                }
                insn.scale = (op == 0x88 || op == 0x8A) ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "mov";
                return insn;
            }
            if (mod == 0 && (rm & 7) == 5) return insn;
            uint8_t base_reg = rm;
            bool has_index = false;
            uint8_t index_reg = 0;
            uint8_t scale = 1;
            if ((rm & 7) == 4) {
                if (pos >= max_len) return insn;
                const uint8_t sib = code[pos++];
                if (mod == 0 && (sib & 7) == 5) return insn;
                base_reg = static_cast<uint8_t>((sib & 7) | (rex_b ? 8 : 0));
                const uint8_t idx = static_cast<uint8_t>(((sib >> 3) & 7) | (rex_x ? 8 : 0));
                if (idx != 4) {
                    has_index = true;
                    index_reg = idx;
                    scale = static_cast<uint8_t>(1u << ((sib >> 6) & 3));
                }
            }
            int64_t disp = 0;
            if (mod == 1) {
                if (pos + 1 > max_len) return insn;
                disp = static_cast<int8_t>(code[pos++]);
            } else if (mod == 2) {
                if (pos + 4 > max_len) return insn;
                disp = read_i32(code + pos);
                pos += 4;
            }
            const bool is_load = (op == 0x8A || op == 0x8B);
            const bool is_byte = (op == 0x88 || op == 0x8A);
            const bool is_32bit_mem = (!is_byte && !pfx_66 && !rex_w);
            insn.index_reg = has_index ? index_reg : 4;
            insn.mem_scale = scale;
            insn.is_64bit = rex_w && !is_byte;
            insn.scale = is_byte ? 1 : (pfx_66 ? 2 : (is_32bit_mem ? 4 : 8));
            insn.imm = disp;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov";
            if ((is_byte || pfx_66 || is_32bit_mem) && !has_index) {
                insn.kind = is_load ? OpKind::MovSizedRegMem : OpKind::MovSizedMemReg;
                insn.dst_reg = is_load ? reg : base_reg;
                insn.src_reg = is_load ? base_reg : reg;
            } else if (is_load) {
                insn.kind = has_index ? OpKind::MovRegMemSib : OpKind::MovRegMemDisp;
                insn.dst_reg = reg;
                insn.src_reg = base_reg;
            } else {
                insn.kind = has_index ? OpKind::MovMemSibReg : OpKind::MovMemDispReg;
                insn.dst_reg = base_reg;
                insn.src_reg = reg;
            }
            return insn;
        }
        pos--;
    }

    // MOV r/m, imm8/imm32 (0xC6 /0 e 0xC7 /0)
    if ((op == 0xC6 || op == 0xC7) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t subop = (modrm >> 3) & 7;
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if ((op == 0xC6 || op == 0xC7) && subop == 0 && mod == 0 && (modrm & 7) == 5) {
            const size_t disp_size = 4;
            const size_t imm_size = op == 0xC6 ? 1 : (pfx_66 && !rex_w ? 2 : 4);
            if (pos + disp_size + imm_size > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += disp_size;
            insn.imm = op == 0xC6 ? static_cast<int8_t>(code[pos])
                : (imm_size == 2 ? read_i16(code + pos) : read_i32(code + pos));
            pos += imm_size;
            insn.kind = OpKind::MovMemImm;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.is_64bit = op == 0xC7 && rex_w;
            insn.scale = op == 0xC6 ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov";
            return insn;
        }
        if (op == 0xC7 && subop == 0 && mod == 3 && pos + 4 <= max_len) {
            insn.dst_reg = rm;
            insn.imm = read_i32(code + pos);
            insn.is_64bit = rex_w;
            insn.kind = rex_w ? OpKind::MovRegImm64 : OpKind::MovRegImm32;
            insn.length = static_cast<uint8_t>(pos + 4);
            insn.raw_mnemonic = "mov";
            return insn;
        }
        if (subop == 0 && mod != 3 && !(mod == 0 && (rm & 7) == 5)) {
            const MemOperand mem = parse_mem_operand(
                code, max_len, pos, mod, static_cast<uint8_t>(modrm & 7), rex_b, rex_x);
            if (!mem.ok) return insn;
            int64_t imm = 0;
            if (op == 0xC6) {
                if (pos + 1 > max_len) return insn;
                imm = static_cast<int8_t>(code[pos++]);
            } else {
                const size_t imm_size = pfx_66 && !rex_w ? 2 : 4;
                if (pos + imm_size > max_len) return insn;
                imm = imm_size == 2 ? read_i16(code + pos) : read_i32(code + pos);
                pos += imm_size;
            }
            insn.kind = OpKind::MovMemImm;
            insn.dst_reg = mem.base;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.imm = imm;
            insn.is_64bit = (op == 0xC7) && rex_w;
            insn.scale = (op == 0xC6) ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "mov";
            return insn;
        }
        pos--;
    }

    // MOVSXD r64, r/m32 (0x63 com REX.W)
    if (op == 0x63 && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if (rex_w) {
            insn.dst_reg = reg;
            insn.imm = 32;
            insn.is_64bit = true;
            insn.raw_mnemonic = "movsxd";
            if (mod == 3) {
                insn.kind = OpKind::MovsxRegReg;
                insn.src_reg = rm;
            } else if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int64_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::MovsxRegRipMem;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::MovsxRegMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
    }

    // Group 5: 0xFF /2 (call r64 / call [rip+disp32]), /4 (jmp r64 / jmp [rip+disp32]), /6 (push [mem]) e 0x8F /0 (pop [mem])
    if ((op == 0xFF || op == 0x8F) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t subop = (modrm >> 3) & 7;
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));

        // INC/DEC [RIP+disp32], including locked variants.
        if (op == 0xFF && mod == 0 && (modrm & 7) == 5 &&
            (subop == 0 || subop == 1) && pos + 4 <= max_len) {
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::AluRipImm;
            insn.locked = pfx_lock;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.scale = subop == 0 ? 0 : 5;
            insn.imm = 1;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = subop == 0 ? "inc" : "dec";
            return insn;
        }
        if (op == 0xFF && (modrm == 0x15 || modrm == 0x25) && pos + 4 <= max_len) {
            const bool is_call = (modrm == 0x15);
            const int32_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = is_call ? OpKind::CallRipRelMem : OpKind::JmpRipRelMem;
            insn.length = static_cast<uint8_t>(pos);
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.raw_mnemonic = is_call ? "call [rip+disp32]" : "jmp [rip+disp32]";
            return insn;
        }
        if (mod != 3 && !(mod == 0 && (rm & 7) == 5) &&
            ((op == 0xFF && (subop == 0 || subop == 1 || subop == 2 || subop == 4 || subop == 6)) || (op == 0x8F && subop == 0))) {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            if (op == 0x8F) {
                insn.kind = OpKind::PopMem;
                insn.raw_mnemonic = "pop";
            } else if (subop == 0) {
                insn.kind = OpKind::IncMem;
                insn.raw_mnemonic = "inc";
            } else if (subop == 1) {
                insn.kind = OpKind::DecMem;
                insn.raw_mnemonic = "dec";
            } else if (subop == 6) {
                insn.kind = OpKind::PushMem;
                insn.raw_mnemonic = "push";
            } else if (subop == 2) {
                insn.kind = OpKind::CallMemDisp;
                insn.raw_mnemonic = "call";
            } else {
                insn.kind = OpKind::JmpMemDisp;
                insn.raw_mnemonic = "jmp";
            }
            insn.dst_reg = mem.base;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0xFF && mod == 3) {
            if (subop == 0 || subop == 1) {
                insn.kind = (subop == 0) ? OpKind::IncReg : OpKind::DecReg;
                insn.dst_reg = rm;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = std::string(subop == 0 ? "inc " : "dec ") + reg_name(rm);
                return insn;
            }
            if (subop == 2) {
                insn.kind = OpKind::CallReg;
                insn.dst_reg = rm;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "call " + reg_name(rm);
                return insn;
            }
            if (subop == 4) {
                insn.kind = OpKind::JmpReg;
                insn.dst_reg = rm;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "jmp " + reg_name(rm);
                return insn;
            }
            if (subop == 6) {
                insn.kind = OpKind::PushReg;
                insn.dst_reg = rm;
                insn.is_64bit = true;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "push " + reg_name(rm);
                return insn;
            }
        }
    }

    // Group 3: 0xF6 /0 (test r/m8, imm8) e 0xF7 /0 (test r/m, imm32), /2 (not r), /3 (neg r), /4 (mul r), /5 (imul r), /6 (div r), /7 (idiv r)
    if ((op == 0xF6 || op == 0xF7) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t subop = (modrm >> 3) & 7;
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        const size_t imm_sz = (op == 0xF6) ? 1 : 4;
        if (subop == 0 && mod == 3 && pos + imm_sz <= max_len) {
            insn.kind = (op == 0xF6) ? OpKind::TestRegImm8 : OpKind::TestRegImm;
            insn.dst_reg = rm;
            insn.imm = (op == 0xF6) ? static_cast<int8_t>(code[pos]) : read_i32(code + pos);
            pos += imm_sz;
            insn.is_64bit = (op == 0xF7) && rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "test " + reg_name(rm);
            return insn;
        }
        if ((subop == 0 || (op == 0xF7 && (subop == 2 || subop == 3))) && mod != 3 && !(mod == 0 && (rm & 7) == 5)) {
            uint8_t base_reg = rm;
            if ((rm & 7) == 4) {
                if (pos >= max_len) return insn;
                base_reg = static_cast<uint8_t>((code[pos++] & 7) | (rex_b ? 8 : 0));
            }
            int64_t disp = 0;
            if (mod == 1) {
                if (pos + 1 > max_len) return insn;
                disp = static_cast<int8_t>(code[pos++]);
            } else if (mod == 2) {
                if (pos + 4 > max_len) return insn;
                disp = read_i32(code + pos);
                pos += 4;
            }
            if (subop == 2 || subop == 3) {
                insn.kind = (subop == 2) ? OpKind::NotMem : OpKind::NegMem;
                insn.dst_reg = base_reg;
                insn.mem_disp = disp;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = (subop == 2) ? "not" : "neg";
                return insn;
            }
            if (pos + imm_sz <= max_len) {
                insn.kind = (op == 0xF6) ? OpKind::TestMemImm8 : OpKind::TestMemImm;
                insn.dst_reg = base_reg;
                insn.mem_disp = disp;
                insn.imm = (op == 0xF6) ? static_cast<int8_t>(code[pos]) : read_i32(code + pos);
                pos += imm_sz;
                insn.is_64bit = (op == 0xF7) && rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "test";
                return insn;
            }
            return insn;
        }
        if (op == 0xF7 && mod == 3 &&
            (subop == 2 || subop == 3 || subop == 4 || subop == 5 || subop == 6 || subop == 7)) {
            const char* mnem = "not ";
            if (subop == 2)      { insn.kind = OpKind::NotReg;   mnem = "not ";  }
            else if (subop == 3) { insn.kind = OpKind::NegReg;   mnem = "neg ";  }
            else if (subop == 4) { insn.kind = OpKind::MulReg;   mnem = "mul ";  }
            else if (subop == 5) { insn.kind = OpKind::Imul1Reg; mnem = "imul "; }
            else if (subop == 6) { insn.kind = OpKind::DivReg;   mnem = "div ";  }
            else                 { insn.kind = OpKind::IdivReg;  mnem = "idiv "; }
            insn.dst_reg = rm;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = std::string(mnem) + reg_name(rm);
            return insn;
        }
        pos--;
    }

    // ModRM ALU register destination with register or memory source.
    if ((op == 0x03 || op == 0x23 || op == 0x2B || op == 0x3B) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if (op == 0x23 && mod == 3) {
            insn.kind = OpKind::AndRegReg;
            insn.dst_reg = reg;
            insn.src_reg = rm;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "and";
            return insn;
        }
        if ((op == 0x3B || op == 0x23) && mod == 0 && (modrm & 7) == 5 && !rex_b) {
            if (pos + 4 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = op == 0x23 ? OpKind::AndRegRipMem : OpKind::CmpRegRipRel;
            insn.dst_reg = reg;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = op == 0x23 ? "and" : "cmp";
            return insn;
        }
        if (op == 0x03 && mod == 0 && (modrm & 7) == 5) {
            if (pos + 4 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::AddRegRipMem;
            insn.dst_reg = reg;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "add";
            return insn;
        }
        if (mod != 3 && !(mod == 0 && (rm & 7) == 5)) {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.kind = (op == 0x03) ? OpKind::AddRegMem :
                        ((op == 0x23) ? OpKind::AndRegMem :
                        ((op == 0x2B) ? OpKind::SubRegMem : OpKind::CmpRegMem));
            insn.dst_reg = reg;
            insn.src_reg = mem.base;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.imm = mem.disp;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = (op == 0x03) ? "add" :
                                ((op == 0x23) ? "and" :
                                ((op == 0x2B) ? "sub" : "cmp"));
            return insn;
        }
        pos--;
    }

    if ((op == 0x01 || op == 0x09 || op == 0x0B || op == 0x11 || op == 0x19 || op == 0x21 || op == 0x29 || op == 0x31 || op == 0x33 || op == 0x39 || op == 0x85) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if (op == 0x33 && mod != 3) {
            insn.dst_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "xor";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::XorRegRipMem;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::XorRegMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
                insn.imm = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x0B && mod != 3) {
            insn.dst_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "or";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::OrRegRipMem;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::OrRegMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.imm = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x01 && mod != 3 && !(mod == 0 && (rm & 7) == 5)) {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.kind = OpKind::AddMemReg;
            insn.dst_reg = mem.base;
            insn.src_reg = reg;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "add";
            return insn;
        }
        if (op == 0x09 && mod != 3) {
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "or";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::OrRipMemReg;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::OrMemReg;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x21 && mod != 3) {
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "and";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::AndRipMemReg;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::AndMemReg;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x29 && mod != 3) {
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "sub";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::SubRipMemReg;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::SubMemReg;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x39 && mod != 3) {
            insn.dst_reg = rm;
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "cmp";
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int64_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::CmpRipReg;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::CmpMemReg;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op == 0x85 && mod != 3) {
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "test";
            if (mod == 0 && (modrm & 7) == 5 && !rex_b) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::TestMemReg;
                insn.mem_index = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::TestMemReg;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if ((modrm & 0xC0) == 0xC0) {
            insn.dst_reg = rm;
            insn.src_reg = reg;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            if (op == 0x01) { insn.kind = OpKind::AddRegReg;  insn.raw_mnemonic = "add"; }
            if (op == 0x09) { insn.kind = OpKind::OrRegReg;   insn.raw_mnemonic = "or"; }
            if (op == 0x0B) { insn.kind = OpKind::OrRegReg; insn.dst_reg = reg; insn.src_reg = rm; insn.raw_mnemonic = "or"; }
            if (op == 0x11) { insn.kind = OpKind::AdcRegReg;  insn.raw_mnemonic = "adc"; }
            if (op == 0x19) { insn.kind = OpKind::SbbRegReg;  insn.raw_mnemonic = "sbb"; }
            if (op == 0x21) { insn.kind = OpKind::AndRegReg;  insn.raw_mnemonic = "and"; }
            if (op == 0x29) { insn.kind = OpKind::SubRegReg;  insn.raw_mnemonic = "sub"; }
            if (op == 0x31) { insn.kind = OpKind::XorRegReg;  insn.raw_mnemonic = "xor"; }
            if (op == 0x39) { insn.kind = OpKind::CmpRegReg;  insn.raw_mnemonic = "cmp"; }
            if (op == 0x85) { insn.kind = OpKind::TestRegReg; insn.raw_mnemonic = "test"; }
            return insn;
        }
    }

    // IMUL r, r/m, imm8/imm32 (0x6B / 0x69)
    if ((op == 0x69 || op == 0x6B) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
        MemOperand mem;
        if (mod != 3) {
            mem = parse_mem_operand(
                code, max_len, pos, mod, static_cast<uint8_t>(modrm & 7), rex_b, rex_x);
            if (!mem.ok) return insn;
        }
        int64_t imm = 0;
        if (op == 0x6B && pos < max_len) {
            imm = static_cast<int8_t>(code[pos++]);
        } else if (op == 0x69 && pos + 4 <= max_len) {
            imm = read_i32(code + pos);
            pos += 4;
        } else {
            return insn;
        }
        insn.is_64bit = rex_w;
        insn.dst_reg = reg;
        insn.imm = imm;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "imul";
        if (mod == 3) {
            insn.kind = OpKind::ImulRegRegImm;
            insn.src_reg = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            return insn;
        }
        insn.kind = OpKind::ImulRegMemImm;
        insn.src_reg = mem.base;
        insn.mem_index = mem.index;
        insn.mem_scale = mem.scale;
        insn.mem_disp = mem.disp;
        insn.scale = 4;
        if (rex_w) insn.scale = 8;
        insn.length = static_cast<uint8_t>(pos);
        return insn;
    }

    // Shift byte register by an immediate count or by the implicit count 1.
    if ((op == 0xC0 && pos + 2 <= max_len) || (op == 0xD0 && pos < max_len)) {
        const uint8_t modrm = code[pos++];
        const uint8_t subop = (modrm >> 3) & 7;
        if ((modrm >> 6) == 3 && (subop == 4 || subop == 5 || subop == 7)) {
            const uint8_t rm = modrm & 7;
            insn.dst_reg = rex_present ? static_cast<uint8_t>(rm | (rex_b ? 8 : 0))
                                       : static_cast<uint8_t>(rm & 3);
            insn.dst_byte_high = !rex_present && rm >= 4;
            insn.imm = op == 0xD0 ? 1 : code[pos++];
            insn.scale = subop;
            insn.kind = OpKind::ShiftByteRegImm;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "shift";
            return insn;
        }
    }

    // Group 2 shifts & rotates: 0xC1 / 0xD1 / 0xD3 /0 (rol), /1 (ror), /4 (shl), /5 (shr), /7 (sar)
    if ((op == 0xC1 || op == 0xD1 || op == 0xD3) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t subop = (modrm >> 3) & 7;
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        if (mod == 3) {
            uint8_t imm8 = 1;
            if (op == 0xC1) {
                if (pos >= max_len) return insn;
                imm8 = code[pos++] & 0x3F;
            }
            const bool is_cl = (op == 0xD3);
            insn.dst_reg = rm;
            insn.imm = is_cl ? 0 : imm8;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            if (subop == 0) { insn.kind = is_cl ? OpKind::RolRegCl : OpKind::RolRegImm; insn.raw_mnemonic = "rol"; return insn; }
            if (subop == 1) { insn.kind = is_cl ? OpKind::RorRegCl : OpKind::RorRegImm; insn.raw_mnemonic = "ror"; return insn; }
            if (subop == 4) { insn.kind = is_cl ? OpKind::ShlRegCl : OpKind::ShlRegImm; insn.raw_mnemonic = "shl"; return insn; }
            if (subop == 5) { insn.kind = is_cl ? OpKind::ShrRegCl : OpKind::ShrRegImm; insn.raw_mnemonic = "shr"; return insn; }
            if (subop == 7) { insn.kind = is_cl ? OpKind::SarRegCl : OpKind::SarRegImm; insn.raw_mnemonic = "sar"; return insn; }
        } else if (!(mod == 0 && (rm & 7) == 5) &&
                   (subop == 0 || subop == 1 || subop == 4 || subop == 5 || subop == 7)) {
            uint8_t base_reg = rm;
            if ((rm & 7) == 4) {
                if (pos >= max_len) return insn;
                base_reg = static_cast<uint8_t>((code[pos++] & 7) | (rex_b ? 8 : 0));
            }
            int64_t disp = 0;
            if (mod == 1) {
                if (pos + 1 > max_len) return insn;
                disp = static_cast<int8_t>(code[pos++]);
            } else if (mod == 2) {
                if (pos + 4 > max_len) return insn;
                disp = read_i32(code + pos);
                pos += 4;
            }
            uint8_t imm8 = 1;
            if (op == 0xC1) {
                if (pos >= max_len) return insn;
                imm8 = code[pos++] & 0x3F;
            }
            const bool is_cl = (op == 0xD3);
            insn.kind = is_cl ? OpKind::ShiftMemCl : OpKind::ShiftMemImm;
            insn.dst_reg = base_reg;
            insn.mem_disp = disp;
            insn.scale = subop;
            insn.imm = is_cl ? 0 : imm8;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            if (subop == 0)      insn.raw_mnemonic = "rol";
            else if (subop == 1) insn.raw_mnemonic = "ror";
            else if (subop == 4) insn.raw_mnemonic = "shl";
            else if (subop == 5) insn.raw_mnemonic = "shr";
            else                 insn.raw_mnemonic = "sar";
            return insn;
        }
    }

    // XOR accumulator-immediate: 0x35 imm32 (or sign-extended imm32 with REX.W).
    if (op == 0x35 && pos + 4 <= max_len) {
        insn.kind = OpKind::XorRegImm32;
        insn.dst_reg = 0;
        insn.imm = read_i32(code + pos);
        insn.is_64bit = rex_w;
        insn.scale = rex_w ? 8 : 4;
        pos += 4;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "xor";
        return insn;
    }

    // Group 1: 0x80/0x82 (8-bit), 0x81 e 0x83.
    if ((op == 0x80 || op == 0x81 || op == 0x82 || op == 0x83) && pos < max_len) {
        const uint8_t modrm = code[pos++];
        const uint8_t mod = (modrm >> 6) & 3;
        const uint8_t subop = (modrm >> 3) & 7;
        const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
        const bool is_8bit = (op == 0x80 || op == 0x82);
        if (is_8bit && subop == 7 && mod == 0 && (modrm & 7) == 5) {
            if (pos + 5 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.imm = static_cast<int8_t>(code[pos++]);
            insn.kind = OpKind::CmpMemImm8;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "cmp";
            return insn;
        }
        if (op == 0x83 && subop == 7 && mod == 0 && (modrm & 7) == 5) {
            if (pos + 5 > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            const int64_t imm = static_cast<int8_t>(code[pos++]);
            insn.kind = OpKind::CmpRipImm;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.imm = imm;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "cmp";
            return insn;
        }
        // RIP-relative ALU operands use the address after the immediate as base.
        if (mod == 0 && (modrm & 7) == 5 &&
            (subop == 0 || subop == 1 || subop == 4 || subop == 5 || subop == 6)) {
            const size_t immediate_size = op == 0x81 ? 4 : 1;
            if (pos + 4 + immediate_size > max_len) return insn;
            const int64_t disp = read_i32(code + pos);
            pos += 4;
            insn.imm = immediate_size == 4 ? read_i32(code + pos)
                                           : static_cast<int8_t>(code[pos]);
            pos += immediate_size;
            insn.kind = is_8bit ? OpKind::AluRipImm8 : OpKind::AluRipImm;
            insn.locked = pfx_lock;
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            insn.scale = subop;
            insn.is_64bit = !is_8bit && rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = subop == 0 ? "add" : subop == 1 ? "or" :
                                subop == 4 ? "and" : subop == 5 ? "sub" : "xor";
            return insn;
        }
        if (mod != 3 && !(mod == 0 && (rm & 7) == 5) &&
            (subop == 0 || subop == 1 || subop == 4 || subop == 5 || subop == 6 || subop == 7)) {
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            int64_t imm = 0;
            if ((op == 0x80 || op == 0x82 || op == 0x83) && pos + 1 <= max_len) {
                imm = static_cast<int8_t>(code[pos++]);
            } else if (op == 0x81 && pos + (pfx_66 && !rex_w ? 2 : 4) <= max_len) {
                if (pfx_66 && !rex_w) {
                    uint16_t value = 0;
                    std::memcpy(&value, code + pos, sizeof(value));
                    imm = value;
                    pos += 2;
                } else {
                    imm = read_i32(code + pos);
                    pos += 4;
                }
            } else {
                return insn;
            }
            insn.dst_reg = mem.base;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.imm = imm;
            insn.is_64bit = !is_8bit && rex_w;
            insn.scale = is_8bit ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
            insn.locked = pfx_lock;
            insn.length = static_cast<uint8_t>(pos);
            if (subop == 7) {
                insn.kind = is_8bit ? OpKind::CmpMemImm8 : OpKind::CmpMemImm;
                insn.raw_mnemonic = "cmp";
            } else {
                insn.kind = is_8bit ? OpKind::AluMemImm8 : OpKind::AluMemImm;
                insn.scale = subop;
                if (subop == 0)      insn.raw_mnemonic = "add";
                else if (subop == 1) insn.raw_mnemonic = "or";
                else if (subop == 4) insn.raw_mnemonic = "and";
                else if (subop == 5) insn.raw_mnemonic = "sub";
                else                 insn.raw_mnemonic = "xor";
            }
            return insn;
        }
        if ((modrm & 0xC0) == 0xC0) {
            int64_t imm = 0;
            if ((op == 0x80 || op == 0x82 || op == 0x83) && pos + 1 <= max_len) {
                imm = static_cast<int8_t>(code[pos++]);
            } else if (op == 0x81 && pos + (pfx_66 && !rex_w ? 2 : 4) <= max_len) {
                if (pfx_66 && !rex_w) {
                    uint16_t value = 0;
                    std::memcpy(&value, code + pos, sizeof(value));
                    imm = value;
                    pos += 2;
                } else {
                    imm = read_i32(code + pos);
                    pos += 4;
                }
            } else {
                return insn;
            }
            insn.dst_reg = rm;
            insn.imm = imm;
            insn.is_64bit = !is_8bit && rex_w;
            insn.scale = is_8bit ? 1 : (rex_w ? 8 : (pfx_66 ? 2 : 4));
            insn.length = static_cast<uint8_t>(pos);
            if (is_8bit) {
                insn.dst_byte_high = !rex_present && (modrm & 7) >= 4;
                if (insn.dst_byte_high) insn.dst_reg = (modrm & 7) - 4;
                if (subop == 0 || subop == 1 || subop == 5 || subop == 6) {
                    insn.kind = OpKind::AluByteRegImm; insn.scale = subop;
                    insn.raw_mnemonic = "alu"; return insn;
                }
                if (subop == 4) { insn.kind = OpKind::AndByteRegImm; insn.raw_mnemonic = "and"; return insn; }
                if (subop == 7) { insn.kind = OpKind::CmpRegImm8; insn.raw_mnemonic = "cmp"; return insn; }
            } else {
                if (subop == 0) { insn.kind = OpKind::AddRegImm32; insn.raw_mnemonic = "add"; return insn; }
                if (subop == 1) { insn.kind = OpKind::OrRegImm32;  insn.raw_mnemonic = "or";  return insn; }
                if (subop == 2) { insn.kind = OpKind::AdcRegImm32; insn.raw_mnemonic = "adc"; return insn; }
                if (subop == 3) { insn.kind = OpKind::SbbRegImm32; insn.raw_mnemonic = "sbb"; return insn; }
                if (subop == 4) { insn.kind = OpKind::AndRegImm32; insn.raw_mnemonic = "and"; return insn; }
                if (subop == 5) { insn.kind = OpKind::SubRegImm32; insn.raw_mnemonic = "sub"; return insn; }
                if (subop == 6) { insn.kind = OpKind::XorRegImm32; insn.raw_mnemonic = "xor"; return insn; }
                if (subop == 7) {
                    insn.kind = insn.scale == 2 ? OpKind::CmpRegImm16 : OpKind::CmpRegImm32;
                    insn.raw_mnemonic = "cmp";
                    return insn;
                }
            }
        }
    }

    // LOOP/LOOPE/LOOPNE and JRCXZ rel8.
    if (op >= 0xE0 && op <= 0xE3 && pos < max_len) {
        const int8_t rel = static_cast<int8_t>(code[pos++]);
        insn.kind = op == 0xE0 ? OpKind::LoopneRel : op == 0xE1 ? OpKind::LoopeRel
            : op == 0xE2 ? OpKind::LoopRel : OpKind::JrcxzRel;
        insn.length = static_cast<uint8_t>(pos);
        insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + rel);
        insn.raw_mnemonic = op == 0xE0 ? "loopne" : op == 0xE1 ? "loope"
            : op == 0xE2 ? "loop" : "jrcxz";
        return insn;
    }

    // Short jumps (rel8)
    if ((op == 0xEB || (op >= 0x70 && op <= 0x7F)) &&
        pos + 1 <= max_len) {
        const int8_t rel = static_cast<int8_t>(code[pos++]);
        insn.length = static_cast<uint8_t>(pos);
        insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + rel);
        switch (op) {
            case 0xEB: insn.kind = OpKind::JmpRel; insn.raw_mnemonic = "jmp"; break;
            case 0x72: insn.kind = OpKind::JbRel;  insn.raw_mnemonic = "jb";  break;
            case 0x73: insn.kind = OpKind::JaeRel; insn.raw_mnemonic = "jae"; break;
            case 0x74: insn.kind = OpKind::JeRel;  insn.raw_mnemonic = "je";  break;
            case 0x75: insn.kind = OpKind::JneRel; insn.raw_mnemonic = "jne"; break;
            case 0x76: insn.kind = OpKind::JbeRel; insn.raw_mnemonic = "jbe"; break;
            case 0x77: insn.kind = OpKind::JaRel;  insn.raw_mnemonic = "ja";  break;
            case 0x7C: insn.kind = OpKind::JlRel;  insn.raw_mnemonic = "jl";  break;
            case 0x7D: insn.kind = OpKind::JgeRel; insn.raw_mnemonic = "jge"; break;
            case 0x7E: insn.kind = OpKind::JleRel; insn.raw_mnemonic = "jle"; break;
            case 0x7F: insn.kind = OpKind::JgRel;  insn.raw_mnemonic = "jg";  break;
            default: {
                static const char* names[16] = {"jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja",
                                                 "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg"};
                insn.kind = OpKind::JccRel;
                insn.imm = op & 0x0F;
                insn.raw_mnemonic = names[op & 0x0F];
                break;
            }
        }
        return insn;
    }

    // CALL rel32 / JMP rel32
    if ((op == 0xE8 || op == 0xE9) && pos + 4 <= max_len) {
        const int32_t rel = read_i32(code + pos);
        pos += 4;
        insn.kind = (op == 0xE8) ? OpKind::CallRel32 : OpKind::JmpRel;
        insn.length = static_cast<uint8_t>(pos);
        insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + rel);
        insn.raw_mnemonic = (op == 0xE8) ? "call" : "jmp";
        return insn;
    }

    // ADD AL, imm8 (accumulator byte encoding).
    if (op == 0x04 && pos < max_len) {
        insn.kind = OpKind::AddAlImm8;
        insn.imm = code[pos++];
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = "add al, imm8";
        return insn;
    }

    // ADD EAX/RAX, imm32 (short accumulator encoding).
    if (op == 0x05 && pos + 4 <= max_len) {
        insn.kind = rex_w ? OpKind::AddRaxImm32 : OpKind::AddEaxImm32;
        insn.is_64bit = rex_w;
        insn.imm = read_i32(code + pos);
        if (!rex_w) insn.imm = static_cast<uint32_t>(insn.imm);
        pos += 4;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "add rax, imm32" : "add eax, imm32";
        return insn;
    }

    // OR EAX/RAX, imm32 (short accumulator encoding).
    if (op == 0x0D && pos + 4 <= max_len) {
        insn.kind = OpKind::OrRegImm32;
        insn.dst_reg = 0;
        insn.is_64bit = rex_w;
        insn.imm = read_i32(code + pos);
        if (!rex_w) insn.imm = static_cast<uint32_t>(insn.imm);
        pos += 4;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "or rax, imm32" : "or eax, imm32";
        return insn;
    }

    // AND EAX/RAX, imm32 (short accumulator encoding).
    if (op == 0x25 && pos + 4 <= max_len) {
        insn.kind = OpKind::AndRegImm32;
        insn.dst_reg = 0;
        insn.is_64bit = rex_w;
        insn.imm = read_i32(code + pos);
        if (!rex_w) insn.imm = static_cast<uint32_t>(insn.imm);
        pos += 4;
        insn.length = static_cast<uint8_t>(pos);
        insn.raw_mnemonic = rex_w ? "and rax, imm32" : "and eax, imm32";
        return insn;
    }

    // Two-byte opcodes (0x0F ...)
    if (op == 0x0F && pos < max_len) {
        const uint8_t op2 = code[pos++];
        if (op2 == 0xAE && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t subop = (modrm >> 3) & 7;
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if ((subop == 0 || subop == 1) && mod != 3) {
                insn.kind = subop == 0 ? OpKind::FxSaveMem : OpKind::FxRestoreMem;
                insn.is_64bit = rex_w;
                insn.raw_mnemonic = subop == 0 ? "fxsave" : "fxrstor";
                if (mod == 0 && (rm & 7) == 5 && !rex_b) {
                    if (pos + 4 > max_len) return DecodedInsn{};
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.src_reg = 0xFF;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                } else {
                    const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                    if (!mem.ok) return DecodedInsn{};
                    insn.src_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.length = static_cast<uint8_t>(pos);
                return insn;
            }
        }
        if (op2 == 0x38 && pos + 1 < max_len && code[pos] == 0x00 && pfx_66) {
            ++pos; // PSHUFB map opcode
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            insn.raw_mnemonic = "pshufb";
            if (mod == 3) {
                insn.kind = OpKind::PshufbXmmReg;
                insn.src_reg = rm;
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok || (mod == 0 && (rm & 7) == 5)) return insn;
                insn.kind = OpKind::PshufbXmmMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op2 == 0x38 && pos + 1 < max_len && (code[pos] == 0xF0 || code[pos] == 0xF1) && !pfx_f2 && !pfx_f3) {
            const uint8_t op3 = code[pos++];
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            if (mod == 3) return insn;
            insn.dst_reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            insn.imm = rex_w ? 8 : (pfx_66 ? 2 : 4);
            insn.raw_mnemonic = "movbe";
            if (mod == 0 && (rm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.src_reg = 0xFF;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.kind = op3 == 0xF0 ? OpKind::MovbeRegMem : OpKind::MovbeMemReg;
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }
        if (op2 == 0x0B) {
            insn.kind = OpKind::Ud2;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "ud2";
            return insn;
        }
        if (op2 == 0x05) {
            insn.kind = OpKind::Syscall;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "syscall";
            return insn;
        }
        if (op2 == 0x1F && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if ((modrm & 0x38) == 0) { // /0
                if (mod == 3) {
                    insn.kind = OpKind::Nop;
                    insn.length = static_cast<uint8_t>(pos);
                    insn.raw_mnemonic = "nop";
                    return insn;
                }
                if (mod == 0 && (rm & 7) == 5) {
                    if (pos + 4 > max_len) return insn;
                    pos += 4; // RIP-relative addressing operand, no memory access occurs.
                } else {
                    const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                    if (!mem.ok) return insn;
                }
                insn.kind = OpKind::Nop;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "nop";
                return insn;
            }
        }
        if (op2 >= 0x80 && op2 <= 0x8F && pos + 4 <= max_len) {
            const int32_t rel = read_i32(code + pos);
            pos += 4;
            insn.kind = OpKind::JccRel;
            insn.imm = op2 & 0x0F;
            insn.length = static_cast<uint8_t>(pos);
            insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + rel);
            static const char* names[16] = {"jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja",
                                             "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg"};
            insn.raw_mnemonic = names[op2 & 0x0F];
            return insn;
        }

        // CMOVcc (0x0F 0x40..0x4F) e SETcc (0x0F 0x90..0x9F)
        if (((op2 >= 0x40 && op2 <= 0x4F) || (op2 >= 0x90 && op2 <= 0x9F)) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const bool is_cmov = (op2 >= 0x40 && op2 <= 0x4F);
            const uint8_t mod = (modrm >> 6) & 3;
            if (is_cmov) {
                const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
                insn.imm = op2 & 0x0F;
                insn.is_64bit = rex_w;
                insn.scale = pfx_66 && !rex_w ? 2 : (rex_w ? 8 : 4);
                insn.dst_reg = reg;
                if (mod == 3) {
                    insn.kind = OpKind::CmovccRegReg;
                    insn.src_reg = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
                } else if (mod == 0 && (modrm & 7) == 5) {
                    if (pos + 4 > max_len) return DecodedInsn{};
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.kind = OpKind::CmovccRegRipMem;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                } else {
                    const MemOperand mem = parse_mem_operand(code, max_len, pos, mod,
                        static_cast<uint8_t>(modrm & 7), rex_b, rex_x);
                    if (!mem.ok) return DecodedInsn{};
                    insn.kind = OpKind::CmovccRegMem;
                    insn.src_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmovcc";
                return insn;
            }
            if (mod == 3) {
                insn.kind = OpKind::SetccReg;
                insn.dst_reg = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
                insn.imm = op2 & 0x0F;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "setcc";
                return insn;
            }
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return DecodedInsn{};
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::SetccRipMem;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
            } else {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod,
                    static_cast<uint8_t>(modrm & 7), rex_b, rex_x);
                if (!mem.ok) return DecodedInsn{};
                insn.kind = OpKind::SetccMem;
                insn.src_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
            }
            insn.imm = op2 & 0x0F;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "setcc";
            return insn;
        }

        // MOVZX (0x0F 0xB6/0xB7) e MOVSX (0x0F 0xBE/0xBF)
        if ((op2 == 0xB6 || op2 == 0xB7 || op2 == 0xBE || op2 == 0xBF) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if (mod == 3) {
                insn.kind = (op2 == 0xB6 || op2 == 0xB7) ? OpKind::MovzxRegReg : OpKind::MovsxRegReg;
                insn.dst_reg = reg;
                insn.src_reg = rm;
                insn.imm = (op2 == 0xB6 || op2 == 0xBE) ? 8 : 16;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = (insn.kind == OpKind::MovzxRegReg) ? "movzx" : "movsx";
                return insn;
            }
            if (op2 == 0xBE || op2 == 0xBF) {
                if (pfx_66 && !rex_w) return DecodedInsn{};
                insn.dst_reg = reg;
                insn.scale = op2 == 0xBE ? 1 : 2;
                insn.is_64bit = rex_w;
                insn.raw_mnemonic = "movsx";
                if (mod == 0 && (rm & 7) == 5) {
                    if (pos + 4 > max_len) return DecodedInsn{};
                    const int32_t disp = read_i32(code + pos);
                    pos += 4;
                    insn.kind = OpKind::MovsxSizedRipMem;
                    insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                } else {
                    const auto mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                    if (!mem.ok) return DecodedInsn{};
                    insn.kind = OpKind::MovsxSizedRegMem;
                    insn.src_reg = mem.base;
                    insn.mem_index = mem.index;
                    insn.mem_scale = mem.scale;
                    insn.mem_disp = mem.disp;
                }
                insn.length = static_cast<uint8_t>(pos);
                return insn;
            }
            if ((op2 == 0xB6 || op2 == 0xB7) && mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::MovzxRegRipMem;
                insn.dst_reg = reg;
                insn.scale = (op2 == 0xB6) ? 1 : 2;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "movzx";
                return insn;
            }
            if ((op2 == 0xB6 || op2 == 0xB7) && !(mod == 0 && (modrm & 7) == 5)) {
                const auto mem = parse_mem_operand(code, max_len, pos, mod,
                    static_cast<uint8_t>(modrm & 7), rex_b, rex_x);
                if (!mem.ok) return DecodedInsn{};
                insn.kind = OpKind::MovSizedRegMem;
                insn.dst_reg = reg;
                insn.src_reg = mem.base;
                insn.index_reg = mem.index;
                insn.mem_scale = mem.scale;
                insn.scale = (op2 == 0xB6) ? 1 : 2;
                insn.imm = mem.disp;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "movzx";
                return insn;
            }
        }

        // IMUL r, r/m (0x0F 0xAF)
        if (op2 == 0xAF && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            insn.dst_reg = reg;
            insn.is_64bit = rex_w;
            insn.raw_mnemonic = "imul";
            if (mod == 3) {
                insn.kind = OpKind::ImulRegReg;
                insn.src_reg = rm;
                insn.length = static_cast<uint8_t>(pos);
                return insn;
            }
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::ImulRipMem;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                insn.length = static_cast<uint8_t>(pos);
                return insn;
            }
            const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
            if (!mem.ok) return insn;
            insn.kind = OpKind::ImulRegMem;
            insn.src_reg = mem.base;
            insn.mem_index = mem.index;
            insn.mem_scale = mem.scale;
            insn.mem_disp = mem.disp;
            insn.length = static_cast<uint8_t>(pos);
            return insn;
        }

        // SHLD/SHRD (0x0F 0xA4/0xA5/0xAC/0xAD)
        if ((op2 == 0xA4 || op2 == 0xA5 || op2 == 0xAC || op2 == 0xAD) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm & 0xC0) == 0xC0) {
                const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
                const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
                const bool has_imm = (op2 == 0xA4 || op2 == 0xAC);
                if (has_imm) {
                    if (pos >= max_len) return insn;
                    insn.imm = code[pos++];
                }
                const bool is_shld = (op2 == 0xA4 || op2 == 0xA5);
                insn.kind = is_shld
                    ? (has_imm ? OpKind::ShldRegImm : OpKind::ShldRegCl)
                    : (has_imm ? OpKind::ShrdRegImm : OpKind::ShrdRegCl);
                insn.dst_reg = rm;
                insn.src_reg = reg;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = is_shld ? "shld" : "shrd";
                return insn;
            }
        }

        // CMPXCHG r/m, r (0x0F 0xB1)
        if (op2 == 0xC7 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t subop = (modrm >> 3) & 7;
            const uint8_t rm = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if (pfx_lock && rex_w && subop == 1 && mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::Cmpxchg16bRipRel;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                insn.locked = true;
                insn.is_64bit = true;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmpxchg16b";
                return insn;
            }
            if (pfx_lock && rex_w && subop == 1 && mod != 3 &&
                !(mod == 0 && (modrm & 7) == 5)) {
                const MemOperand mem = parse_mem_operand(code, max_len, pos, mod, rm, rex_b, rex_x);
                if (!mem.ok) return insn;
                insn.kind = OpKind::Cmpxchg16bMem;
                insn.dst_reg = mem.base;
                insn.mem_index = mem.index;
                insn.mem_scale = mem.scale;
                insn.mem_disp = mem.disp;
                insn.locked = true;
                insn.is_64bit = true;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmpxchg16b";
                return insn;
            }
        }

        // CMPXCHG r/m, r (0x0F 0xB1)
        if (op2 == 0xB1 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if (mod == 0 && (modrm & 7) == 5) {
                if (pos + 4 > max_len) return insn;
                const int32_t disp = read_i32(code + pos);
                pos += 4;
                insn.kind = OpKind::CmpxchgRipReg;
                insn.target_addr = static_cast<uint64_t>(static_cast<int64_t>(rip + pos) + disp);
                insn.src_reg = reg;
                insn.is_64bit = rex_w;
                insn.locked = pfx_lock;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmpxchg";
                return insn;
            }
            if (mod == 3) {
                insn.kind = OpKind::CmpxchgRegReg;
                insn.dst_reg = rm;
                insn.src_reg = reg;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmpxchg";
                return insn;
            }
            if (!(mod == 0 && (rm & 7) == 5)) {
                uint8_t base_reg = rm;
                if ((rm & 7) == 4) {
                    if (pos >= max_len) return insn;
                    base_reg = static_cast<uint8_t>((code[pos++] & 7) | (rex_b ? 8 : 0));
                }
                int64_t disp = 0;
                if (mod == 1) {
                    if (pos + 1 > max_len) return insn;
                    disp = static_cast<int8_t>(code[pos++]);
                } else if (mod == 2) {
                    if (pos + 4 > max_len) return insn;
                    disp = read_i32(code + pos);
                    pos += 4;
                }
                insn.kind = OpKind::CmpxchgMemReg;
                insn.dst_reg = base_reg;
                insn.src_reg = reg;
                insn.mem_disp = disp;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "cmpxchg";
                return insn;
            }
        }

        // XADD r/m, r (0x0F 0xC1)
        if (op2 == 0xC1 && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
            if (mod == 3) {
                insn.kind = OpKind::XaddRegReg;
                insn.dst_reg = rm;
                insn.src_reg = reg;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "xadd";
                return insn;
            }
            if (!(mod == 0 && (rm & 7) == 5)) {
                uint8_t base_reg = rm;
                if ((rm & 7) == 4) {
                    if (pos >= max_len) return insn;
                    base_reg = static_cast<uint8_t>((code[pos++] & 7) | (rex_b ? 8 : 0));
                }
                int64_t disp = 0;
                if (mod == 1) {
                    if (pos + 1 > max_len) return insn;
                    disp = static_cast<int8_t>(code[pos++]);
                } else if (mod == 2) {
                    if (pos + 4 > max_len) return insn;
                    disp = read_i32(code + pos);
                    pos += 4;
                }
                insn.kind = OpKind::XaddMemReg;
                insn.dst_reg = base_reg;
                insn.src_reg = reg;
                insn.mem_disp = disp;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                insn.raw_mnemonic = "xadd";
                return insn;
            }
        }

        // BSWAP r32/r64 (0x0F 0xC8..0xCF)
        if (op2 >= 0xC8 && op2 <= 0xCF) {
            const uint8_t reg = static_cast<uint8_t>((op2 - 0xC8) | (rex_b ? 8 : 0));
            insn.kind = OpKind::BswapReg;
            insn.dst_reg = reg;
            insn.is_64bit = rex_w;
            insn.length = static_cast<uint8_t>(pos);
            insn.raw_mnemonic = "bswap " + reg_name(reg);
            return insn;
        }

        // Bit scan, bit test & bit count: BSF/TZCNT (0xBC), BSR/LZCNT (0xBD), POPCNT (F3 0xB8), BT (0xA3)
        if ((op2 == 0xBC || op2 == 0xBD || op2 == 0xA3 || (pfx_f3 && op2 == 0xB8)) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            if ((modrm & 0xC0) == 0xC0) {
                const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
                const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);
                if (op2 == 0xA3) {
                    insn.kind = OpKind::BtRegReg;
                    insn.dst_reg = rm;
                    insn.src_reg = reg;
                    insn.raw_mnemonic = "bt";
                } else {
                    insn.dst_reg = reg;
                    insn.src_reg = rm;
                    if (pfx_f3 && op2 == 0xB8)      { insn.kind = OpKind::PopcntRegReg; insn.raw_mnemonic = "popcnt"; }
                    else if (pfx_f3 && op2 == 0xBC) { insn.kind = OpKind::TzcntRegReg;  insn.raw_mnemonic = "tzcnt"; }
                    else if (pfx_f3 && op2 == 0xBD) { insn.kind = OpKind::LzcntRegReg;  insn.raw_mnemonic = "lzcnt"; }
                    else if (op2 == 0xBC)           { insn.kind = OpKind::BsfRegReg;    insn.raw_mnemonic = "bsf"; }
                    else                            { insn.kind = OpKind::BsrRegReg;    insn.raw_mnemonic = "bsr"; }
                }
                return insn;
            }
        }

        // SSE/SSE2 register-to-register and memory scalar/vector load/store instructions
        if ((op2 == 0x10 || op2 == 0x11 || op2 == 0x28 || op2 == 0x29 || op2 == 0x2A || op2 == 0x2C ||
             op2 == 0x2E || op2 == 0x2F || op2 == 0x51 || op2 == 0x54 || op2 == 0x56 ||
             op2 == 0x57 || op2 == 0x58 || op2 == 0x59 || op2 == 0x5A || op2 == 0x5C ||
             op2 == 0x5D || op2 == 0x5E || op2 == 0x5F || op2 == 0x66 || op2 == 0x6E || op2 == 0x6F ||
             op2 == 0x70 || op2 == 0x72 || op2 == 0x73 || op2 == 0x76 || op2 == 0x7E || op2 == 0x7F ||
             op2 == 0xC6 || op2 == 0xD4 || op2 == 0xDB || op2 == 0xEB || op2 == 0xEF ||
             op2 == 0xFA || op2 == 0xFB || op2 == 0xFE) && pos < max_len) {
            const uint8_t modrm = code[pos++];
            const uint8_t mod = (modrm >> 6) & 3;
            const uint8_t reg = static_cast<uint8_t>(((modrm >> 3) & 7) | (rex_r ? 8 : 0));
            const uint8_t rm  = static_cast<uint8_t>((modrm & 7) | (rex_b ? 8 : 0));

            const bool is_scalar_mem = (op2 == 0x10 || op2 == 0x11) && (pfx_f3 || pfx_f2);
            const bool is_scalar_alu_mem =
                (op2 == 0x58 || op2 == 0x59 || op2 == 0x5C || op2 == 0x5E) && (pfx_f3 || pfx_f2);
            const bool is_ucomi_mem = (op2 == 0x2E) && !pfx_f3 && !pfx_f2;
            const bool is_cvtsi_mem = (op2 == 0x2A) && (pfx_f3 || pfx_f2);
            const bool is_sqrt_mem  = (op2 == 0x51) && (pfx_f3 || pfx_f2);
            const bool is_vec128_float_mem =
                (op2 == 0x58 || op2 == 0x59 || op2 == 0x5C || op2 == 0x5D || op2 == 0x5E || op2 == 0x5F) &&
                !pfx_f3 && !pfx_f2;
            const bool is_vec128_bit_mem =
                ((op2 == 0x54 || op2 == 0x56 || op2 == 0x57) && !pfx_f3 && !pfx_f2) ||
                (op2 == 0xEF && pfx_66);
            const bool is_vec128_int_mem =
                (op2 == 0xD4 || op2 == 0xDB || op2 == 0xEB || op2 == 0xFA || op2 == 0xFB || op2 == 0xFE) && pfx_66;
            const bool is_vec128_mem =
                ((op2 == 0x10 || op2 == 0x11 || op2 == 0x28 || op2 == 0x29) && !pfx_f3 && !pfx_f2) ||
                ((op2 == 0x6F || op2 == 0x7F) && (pfx_66 || pfx_f3));

            if (mod != 3 && (is_scalar_mem || is_scalar_alu_mem || is_ucomi_mem || is_cvtsi_mem ||
                             is_sqrt_mem || is_vec128_float_mem || is_vec128_bit_mem ||
                             is_vec128_int_mem || is_vec128_mem)) {
                if (mod == 0 && (rm & 7) == 5) {
                    return insn;
                }
                uint8_t base_reg = rm;
                if ((rm & 7) == 4) {
                    if (pos >= max_len) return insn;
                    const uint8_t sib = code[pos++];
                    base_reg = static_cast<uint8_t>((sib & 7) | (rex_b ? 8 : 0));
                }
                int64_t disp = 0;
                if (mod == 1) {
                    if (pos + 1 > max_len) return insn;
                    disp = static_cast<int8_t>(code[pos++]);
                } else if (mod == 2) {
                    if (pos + 4 > max_len) return insn;
                    disp = read_i32(code + pos);
                    pos += 4;
                }
                if (is_scalar_alu_mem || is_ucomi_mem || is_cvtsi_mem || is_sqrt_mem) {
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.imm = disp;
                    insn.length = static_cast<uint8_t>(pos);
                    if (is_scalar_alu_mem) {
                        insn.kind = OpKind::ScalarFloatMem;
                        insn.scale = op2;
                        insn.is_64bit = pfx_f2;
                        const char* base_m = (op2 == 0x58) ? "add" : ((op2 == 0x59) ? "mul" : ((op2 == 0x5C) ? "sub" : "div"));
                        insn.raw_mnemonic = std::string(base_m) + (pfx_f2 ? "sd" : "ss");
                    } else if (is_ucomi_mem) {
                        insn.kind = OpKind::UcomiMem;
                        insn.is_64bit = pfx_66;
                        insn.raw_mnemonic = pfx_66 ? "ucomisd" : "ucomiss";
                    } else if (is_cvtsi_mem) {
                        insn.kind = OpKind::Cvtsi2fpMem;
                        insn.is_64bit = pfx_f2;
                        insn.scale = rex_w ? 8 : 4;
                        insn.raw_mnemonic = pfx_f2 ? "cvtsi2sd" : "cvtsi2ss";
                    } else {
                        insn.kind = OpKind::SqrtScalarMem;
                        insn.is_64bit = pfx_f2;
                        insn.raw_mnemonic = pfx_f2 ? "sqrtsd" : "sqrtss";
                    }
                    return insn;
                }
                if (is_vec128_float_mem || is_vec128_bit_mem) {
                    insn.kind = is_vec128_float_mem ? OpKind::Vec128FloatMem : OpKind::Vec128BitwiseMem;
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.scale = op2;
                    insn.is_64bit = is_vec128_float_mem && pfx_66;
                    insn.imm = disp;
                    insn.length = static_cast<uint8_t>(pos);
                    const char* sfx = pfx_66 ? "pd" : "ps";
                    if (op2 == 0x58)      insn.raw_mnemonic = std::string("add") + sfx;
                    else if (op2 == 0x59) insn.raw_mnemonic = std::string("mul") + sfx;
                    else if (op2 == 0x5C) insn.raw_mnemonic = std::string("sub") + sfx;
                    else if (op2 == 0x5D) insn.raw_mnemonic = std::string("min") + sfx;
                    else if (op2 == 0x5E) insn.raw_mnemonic = std::string("div") + sfx;
                    else if (op2 == 0x5F) insn.raw_mnemonic = std::string("max") + sfx;
                    else if (op2 == 0x54) insn.raw_mnemonic = std::string("and") + sfx;
                    else if (op2 == 0x56) insn.raw_mnemonic = std::string("or")  + sfx;
                    else if (op2 == 0x57) insn.raw_mnemonic = std::string("xor") + sfx;
                    else                  insn.raw_mnemonic = "pxor";
                    return insn;
                }
                if (is_vec128_int_mem) {
                    insn.kind = OpKind::Vec128IntMem;
                    insn.dst_reg = reg;
                    insn.src_reg = base_reg;
                    insn.scale = op2;
                    insn.imm = disp;
                    insn.length = static_cast<uint8_t>(pos);
                    if (op2 == 0xD4)      insn.raw_mnemonic = "paddq";
                    else if (op2 == 0xDB) insn.raw_mnemonic = "pand";
                    else if (op2 == 0xEB) insn.raw_mnemonic = "por";
                    else if (op2 == 0xFA) insn.raw_mnemonic = "psubd";
                    else if (op2 == 0xFB) insn.raw_mnemonic = "psubq";
                    else                  insn.raw_mnemonic = "paddd";
                    return insn;
                }
                const bool is_load = (op2 == 0x10 || op2 == 0x28 || op2 == 0x6F);
                if (is_scalar_mem) {
                    insn.kind = pfx_f3
                        ? (is_load ? OpKind::MovssXmmMem : OpKind::MovssMemXmm)
                        : (is_load ? OpKind::MovsdXmmMem : OpKind::MovsdMemXmm);
                    insn.raw_mnemonic = pfx_f3 ? "movss" : "movsd";
                } else {
                    insn.kind = is_load ? OpKind::MovXmm128Mem : OpKind::MovMemXmm128;
                    if (op2 == 0x28 || op2 == 0x29)      insn.raw_mnemonic = pfx_66 ? "movapd" : "movaps";
                    else if (op2 == 0x10 || op2 == 0x11) insn.raw_mnemonic = pfx_66 ? "movupd" : "movups";
                    else                                 insn.raw_mnemonic = pfx_66 ? "movdqa" : "movdqu";
                }
                insn.dst_reg = is_load ? reg : base_reg;
                insn.src_reg = is_load ? base_reg : reg;
                insn.imm = disp;
                insn.length = static_cast<uint8_t>(pos);
                return insn;
            }
            if (mod == 3) {
                insn.dst_reg = reg;
                insn.src_reg = rm;
                insn.is_64bit = rex_w;
                insn.length = static_cast<uint8_t>(pos);

                if (op2 == 0x28 && !pfx_f2 && !pfx_f3) {
                    insn.kind = OpKind::MovapsRegReg; insn.raw_mnemonic = pfx_66 ? "movapd" : "movaps"; return insn;
                }
                if ((op2 == 0x2E || op2 == 0x2F) && !pfx_f2 && !pfx_f3) {
                    insn.kind = pfx_66 ? OpKind::UcomisdXmmXmm : OpKind::UcomissXmmXmm;
                    insn.raw_mnemonic = (op2 == 0x2E) ? (pfx_66 ? "ucomisd" : "ucomiss") : (pfx_66 ? "comisd" : "comiss");
                    return insn;
                }
                if (op2 == 0x57 && !pfx_f2 && !pfx_f3) {
                    insn.kind = OpKind::XorpsRegReg; insn.raw_mnemonic = pfx_66 ? "xorpd" : "xorps"; return insn;
                }
                if (pfx_66 && !pfx_f2 && !pfx_f3) {
                    if (op2 == 0x54) { insn.kind = OpKind::AndpsRegReg; insn.raw_mnemonic = "andpd"; return insn; }
                    if (op2 == 0x56) { insn.kind = OpKind::OrpsRegReg;  insn.raw_mnemonic = "orpd";  return insn; }
                    if (op2 == 0x58 || op2 == 0x59 || op2 == 0x5C || op2 == 0x5D || op2 == 0x5E || op2 == 0x5F) {
                        insn.kind = OpKind::Vec128DoubleReg;
                        insn.scale = op2;
                        if (op2 == 0x58)      insn.raw_mnemonic = "addpd";
                        else if (op2 == 0x59) insn.raw_mnemonic = "mulpd";
                        else if (op2 == 0x5C) insn.raw_mnemonic = "subpd";
                        else if (op2 == 0x5D) insn.raw_mnemonic = "minpd";
                        else if (op2 == 0x5E) insn.raw_mnemonic = "divpd";
                        else                  insn.raw_mnemonic = "maxpd";
                        return insn;
                    }
                    if (op2 == 0xD4 || op2 == 0xDB || op2 == 0xEB || op2 == 0xFA || op2 == 0xFB || op2 == 0xFE) {
                        insn.kind = OpKind::Vec128IntReg;
                        insn.scale = op2;
                        if (op2 == 0xD4)      insn.raw_mnemonic = "paddq";
                        else if (op2 == 0xDB) insn.raw_mnemonic = "pand";
                        else if (op2 == 0xEB) insn.raw_mnemonic = "por";
                        else if (op2 == 0xFA) insn.raw_mnemonic = "psubd";
                        else if (op2 == 0xFB) insn.raw_mnemonic = "psubq";
                        else                  insn.raw_mnemonic = "paddd";
                        return insn;
                    }
                    if ((op2 == 0x72 || op2 == 0x73) && pos < max_len) {
                        const uint8_t subop = (modrm >> 3) & 7;
                        if ((op2 == 0x72 && (subop == 2 || subop == 4 || subop == 6)) ||
                            (op2 == 0x73 && (subop == 2 || subop == 6))) {
                            insn.kind = OpKind::Vec128ShiftImm;
                            insn.dst_reg = rm;
                            insn.is_64bit = (op2 == 0x73);
                            insn.scale = (subop == 2) ? 0 : ((subop == 4) ? 1 : 2);
                            insn.imm = code[pos++];
                            insn.length = static_cast<uint8_t>(pos);
                            if (op2 == 0x72) {
                                insn.raw_mnemonic = (subop == 2) ? "psrld" : ((subop == 4) ? "psrad" : "pslld");
                            } else {
                                insn.raw_mnemonic = (subop == 2) ? "psrlq" : "psllq";
                            }
                            return insn;
                        }
                    }
                    if (op2 == 0x76 || op2 == 0x66) {
                        insn.kind = OpKind::Vec128CmpReg;
                        insn.scale = op2;
                        insn.raw_mnemonic = (op2 == 0x76) ? "pcmpeqd" : "pcmpgtd";
                        return insn;
                    }
                }
                if (!pfx_66 && !pfx_f2 && !pfx_f3) {
                    if (op2 == 0x54) { insn.kind = OpKind::AndpsRegReg; insn.raw_mnemonic = "andps"; return insn; }
                    if (op2 == 0x56) { insn.kind = OpKind::OrpsRegReg;  insn.raw_mnemonic = "orps";  return insn; }
                    if (op2 == 0x58) { insn.kind = OpKind::AddpsRegReg; insn.raw_mnemonic = "addps"; return insn; }
                    if (op2 == 0x59) { insn.kind = OpKind::MulpsRegReg; insn.raw_mnemonic = "mulps"; return insn; }
                    if (op2 == 0x5C) { insn.kind = OpKind::SubpsRegReg; insn.raw_mnemonic = "subps"; return insn; }
                    if (op2 == 0x5D) { insn.kind = OpKind::MinpsXmmXmm; insn.raw_mnemonic = "minps"; return insn; }
                    if (op2 == 0x5E) { insn.kind = OpKind::DivpsRegReg; insn.raw_mnemonic = "divps"; return insn; }
                    if (op2 == 0x5F) { insn.kind = OpKind::MaxpsXmmXmm; insn.raw_mnemonic = "maxps"; return insn; }
                }
                if (op2 == 0xEF && pfx_66) {
                    insn.kind = OpKind::PxorRegReg; insn.raw_mnemonic = "pxor"; return insn;
                }
                if (pfx_66 && op2 == 0x6E) {
                    insn.kind = OpKind::MovqXmmReg;
                    insn.raw_mnemonic = rex_w ? "movq" : "movd";
                    return insn;
                }
                if (pfx_66 && op2 == 0x7E) {
                    insn.kind = OpKind::MovqRegXmm;
                    insn.dst_reg = rm;
                    insn.src_reg = reg;
                    insn.raw_mnemonic = rex_w ? "movq" : "movd";
                    return insn;
                }
                if (((op2 == 0xC6 && !pfx_66 && !pfx_f2 && !pfx_f3) ||
                     (op2 == 0x70 && pfx_66)) && pos < max_len) {
                    insn.imm = code[pos++];
                    insn.length = static_cast<uint8_t>(pos);
                    insn.kind = (op2 == 0xC6) ? OpKind::ShufpsXmmImm : OpKind::PshufdXmmImm;
                    insn.raw_mnemonic = (op2 == 0xC6) ? "shufps" : "pshufd";
                    return insn;
                }
                if (pfx_f3) {
                    if (op2 == 0x10) { insn.kind = OpKind::MovssRegReg;    insn.raw_mnemonic = "movss";    return insn; }
                    if (op2 == 0x2A) { insn.kind = OpKind::Cvtsi2ssXmmReg; insn.raw_mnemonic = "cvtsi2ss"; return insn; }
                    if (op2 == 0x2C) { insn.kind = OpKind::Cvttss2siRegXmm;insn.raw_mnemonic = "cvttss2si";return insn; }
                    if (op2 == 0x51) { insn.kind = OpKind::SqrtssXmmXmm;   insn.raw_mnemonic = "sqrtss";   return insn; }
                    if (op2 == 0x58) { insn.kind = OpKind::AddssRegReg;    insn.raw_mnemonic = "addss";    return insn; }
                    if (op2 == 0x5A) { insn.kind = OpKind::Cvtss2sdXmmXmm; insn.raw_mnemonic = "cvtss2sd"; return insn; }
                    if (op2 == 0x5C) { insn.kind = OpKind::SubssRegReg;    insn.raw_mnemonic = "subss";    return insn; }
                    if (op2 == 0x5D) { insn.kind = OpKind::MinssXmmXmm;    insn.raw_mnemonic = "minss";    return insn; }
                    if (op2 == 0x59) { insn.kind = OpKind::MulssRegReg;    insn.raw_mnemonic = "mulss";    return insn; }
                    if (op2 == 0x5E) { insn.kind = OpKind::DivssRegReg;    insn.raw_mnemonic = "divss";    return insn; }
                    if (op2 == 0x5F) { insn.kind = OpKind::MaxssXmmXmm;    insn.raw_mnemonic = "maxss";    return insn; }
                }
                if (pfx_f2) {
                    if (op2 == 0x10) { insn.kind = OpKind::MovsdRegReg;    insn.raw_mnemonic = "movsd";    return insn; }
                    if (op2 == 0x2A) { insn.kind = OpKind::Cvtsi2sdXmmReg; insn.raw_mnemonic = "cvtsi2sd"; return insn; }
                    if (op2 == 0x2C) { insn.kind = OpKind::Cvttsd2siRegXmm;insn.raw_mnemonic = "cvttsd2si";return insn; }
                    if (op2 == 0x51) { insn.kind = OpKind::SqrtsdXmmXmm;   insn.raw_mnemonic = "sqrtsd";   return insn; }
                    if (op2 == 0x58) { insn.kind = OpKind::AddsdRegReg;    insn.raw_mnemonic = "addsd";    return insn; }
                    if (op2 == 0x5A) { insn.kind = OpKind::Cvtsd2ssXmmXmm; insn.raw_mnemonic = "cvtsd2ss"; return insn; }
                    if (op2 == 0x5C) { insn.kind = OpKind::SubsdRegReg;    insn.raw_mnemonic = "subsd";    return insn; }
                    if (op2 == 0x5D) { insn.kind = OpKind::MinsdXmmXmm;    insn.raw_mnemonic = "minsd";    return insn; }
                    if (op2 == 0x59) { insn.kind = OpKind::MulsdRegReg;    insn.raw_mnemonic = "mulsd";    return insn; }
                    if (op2 == 0x5E) { insn.kind = OpKind::DivsdRegReg;    insn.raw_mnemonic = "divsd";    return insn; }
                    if (op2 == 0x5F) { insn.kind = OpKind::MaxsdXmmXmm;    insn.raw_mnemonic = "maxsd";    return insn; }
                }
            }
        }
    }

    insn.kind = OpKind::Unknown;
    insn.length = 1;
    insn.raw_mnemonic = "db";
    return insn;
}

FunctionPreflight X86Lifter::preflight_function(const uint8_t* code, size_t size,
                                                  uint64_t start, size_t limit) {
    FunctionPreflight result;
    result.address = start;
    if (!code || !size || !limit) return result;
    std::queue<size_t> pending;
    std::unordered_set<size_t> visited;
    pending.push(0);
    bool incomplete = false;
    auto enqueue = [&](uint64_t target) {
        if (target < start || target - start >= size) { incomplete = true; return; }
        pending.push(static_cast<size_t>(target - start));
    };
    while (!pending.empty()) {
        size_t offset = pending.front();
        pending.pop();
        while (offset < size && !visited.count(offset)) {
            result.address = start + offset;
            if (result.instruction_count >= limit) return result;
            const auto insn = decode_one(code + offset, size - offset, start + offset);
            if (insn.kind == OpKind::Unknown || !insn.length || insn.length > size - offset) {
                result.status = PreflightStatus::UnknownInstruction;
                return result;
            }
            visited.insert(offset);
            ++result.instruction_count;
            offset += insn.length;
            if (insn.kind == OpKind::Ret || insn.kind == OpKind::Ud2) break;
            if (insn.kind == OpKind::JmpReg || insn.kind == OpKind::JmpRipRelMem ||
                insn.kind == OpKind::JmpMemDisp) { incomplete = true; break; }
            if (insn.kind == OpKind::JmpRel) { enqueue(insn.target_addr); break; }
            const auto k = insn.kind;
            if (k == OpKind::JeRel || k == OpKind::JneRel || k == OpKind::JlRel ||
                k == OpKind::JgeRel || k == OpKind::JleRel || k == OpKind::JgRel ||
                k == OpKind::JbRel || k == OpKind::JaeRel || k == OpKind::JbeRel ||
                k == OpKind::JaRel || k == OpKind::JccRel || k == OpKind::JrcxzRel ||
                k == OpKind::LoopRel || k == OpKind::LoopeRel || k == OpKind::LoopneRel) {
                enqueue(insn.target_addr);
                if (offset < size) pending.push(offset); else incomplete = true;
                break;
            }
            if (offset == size) incomplete = true;
        }
    }
    result.status = incomplete ? PreflightStatus::Incomplete : PreflightStatus::Decoded;
    return result;
}

std::vector<BasicBlock> X86Lifter::recover_basic_blocks(const uint8_t* code,
                                                        size_t max_len,
                                                        uint64_t start_addr,
                                                        size_t max_insns,
                                                        bool* truncated,
                                                        const std::unordered_set<uint64_t>* function_starts) {
    std::vector<BasicBlock> blocks;
    std::unordered_set<uint64_t> visited_insns;
    std::unordered_set<uint64_t> queued_blocks;
    std::unordered_set<uint64_t> forced_fallthroughs;
    std::queue<uint64_t> worklist;

    const uint64_t end_limit = start_addr + max_len;
    worklist.push(start_addr);
    queued_blocks.insert(start_addr);

    size_t total_insns = 0;
    bool limit_hit = false;

    auto is_cond_branch = [](OpKind k) {
        return k == OpKind::JeRel || k == OpKind::JneRel || k == OpKind::JlRel ||
               k == OpKind::JgeRel || k == OpKind::JleRel || k == OpKind::JgRel ||
               k == OpKind::JbRel || k == OpKind::JaeRel || k == OpKind::JbeRel ||
               k == OpKind::JaRel || k == OpKind::JccRel || k == OpKind::JrcxzRel ||
               k == OpKind::LoopRel || k == OpKind::LoopeRel || k == OpKind::LoopneRel;
    };
    auto looks_like_frame_prologue = [&](uint64_t addr) {
        if (addr < start_addr || addr - start_addr > max_len || max_len - (addr - start_addr) < 4)
            return false;
        const auto offset = static_cast<size_t>(addr - start_addr);
        return code[offset] == 0x55 && code[offset + 1] == 0x48 &&
               code[offset + 2] == 0x89 && code[offset + 3] == 0xE5;
    };

    while (!worklist.empty() && total_insns < max_insns) {
        const uint64_t blk_start = worklist.front();
        worklist.pop();

        if (blk_start < start_addr || blk_start >= end_limit || visited_insns.count(blk_start)) {
            continue;
        }
        // A basic block reached by fallthrough can be the start of an adjacent
        // function. Do not absorb that function into this one.
        if (blk_start != start_addr &&
            ((function_starts && function_starts->count(blk_start)) ||
             looks_like_frame_prologue(blk_start)) &&
            !forced_fallthroughs.count(blk_start)) {
            continue;
        }

        BasicBlock blk;
        blk.start_addr = blk_start;
        size_t offset = static_cast<size_t>(blk_start - start_addr);

        while (offset < max_len && total_insns < max_insns) {
            const uint64_t rip = start_addr + offset;
            if (rip != blk_start && looks_like_frame_prologue(rip)) break;
            if (visited_insns.count(rip)) {
                blk.successors.push_back(rip);
                break;
            }

            DecodedInsn insn = decode_one(code + offset, max_len - offset, rip);
            if (insn.length == 0) {
                break;
            }

            visited_insns.insert(rip);
            blk.insns.push_back(insn);
            offset += insn.length;
            total_insns++;

            if (insn.kind == OpKind::Ret || insn.kind == OpKind::Ud2 || insn.kind == OpKind::JmpReg ||
                insn.kind == OpKind::JmpRipRelMem || insn.kind == OpKind::JmpMemDisp) {
                break;
            }
            if (insn.kind == OpKind::JmpRel) {
                if (insn.target_addr >= start_addr && insn.target_addr < end_limit) {
                    const bool external_function = function_starts && insn.target_addr != start_addr &&
                        function_starts->count(insn.target_addr) != 0;
                    if (!external_function) blk.successors.push_back(insn.target_addr);
                    if (!external_function && !queued_blocks.count(insn.target_addr)) {
                        queued_blocks.insert(insn.target_addr);
                        worklist.push(insn.target_addr);
                    }
                }
                break;
            }
            if (is_cond_branch(insn.kind)) {
                const uint64_t fallthrough = start_addr + offset;
                const bool fallthrough_is_function = fallthrough != start_addr &&
                    ((function_starts && function_starts->count(fallthrough) != 0) ||
                     looks_like_frame_prologue(fallthrough));
                const bool fallthrough_is_known_start = function_starts &&
                    function_starts->count(fallthrough) != 0;
                if (fallthrough < end_limit &&
                    (!fallthrough_is_function || fallthrough_is_known_start)) {
                    blk.successors.push_back(fallthrough);
                    if (fallthrough_is_known_start) {
                        forced_fallthroughs.insert(fallthrough);
                        worklist.push(fallthrough);
                    } else if (!queued_blocks.count(fallthrough)) {
                        queued_blocks.insert(fallthrough);
                        worklist.push(fallthrough);
                    }
                }
                const bool external_function = function_starts && insn.target_addr != start_addr &&
                    function_starts->count(insn.target_addr) != 0;
                if (!external_function && insn.target_addr >= start_addr && insn.target_addr < end_limit) {
                    blk.successors.push_back(insn.target_addr);
                    if (!queued_blocks.count(insn.target_addr)) {
                        queued_blocks.insert(insn.target_addr);
                        worklist.push(insn.target_addr);
                    }
                }
                break;
            }
        }

        if (total_insns >= max_insns && !blk.insns.empty()) {
            const auto kind = blk.insns.back().kind;
            const bool terminal = kind == OpKind::Ret || kind == OpKind::JmpRel ||
                kind == OpKind::JmpReg || kind == OpKind::JmpMemDisp ||
                kind == OpKind::JmpRipRelMem;
            limit_hit = limit_hit || !terminal;
        }

        blk.end_addr = start_addr + offset;
        if (!blk.insns.empty()) {
            blocks.push_back(std::move(blk));
        }
    }

    std::sort(blocks.begin(), blocks.end(), [](const BasicBlock& a, const BasicBlock& b) {
        return a.start_addr < b.start_addr;
    });
    bool unfinished_blocks = false;
    auto pending = worklist;
    while (!pending.empty()) {
        const auto addr = pending.front();
        pending.pop();
        const bool separate_function = addr != start_addr &&
            ((function_starts && function_starts->count(addr) != 0) ||
             looks_like_frame_prologue(addr));
        if (!separate_function && addr >= start_addr && addr < end_limit &&
            !visited_insns.count(addr)) {
            unfinished_blocks = true;
            break;
        }
    }
    if (truncated) *truncated = limit_hit || unfinished_blocks;
    return blocks;
}

LiftedFunction X86Lifter::lift_function(const std::string& name,
                                        const uint8_t* code,
                                        size_t max_len,
                                        uint64_t start_addr,
                                        size_t max_insns,
                                        const std::unordered_set<uint64_t>* function_starts) {
    LiftedFunction fn;
    fn.name = name;
    fn.start_addr = start_addr;

    const auto blocks = recover_basic_blocks(code, max_len, start_addr, max_insns,
                                             &fn.truncated, function_starts);
    for (const auto& blk : blocks) {
        fn.insns.insert(fn.insns.end(), blk.insns.begin(), blk.insns.end());
    }
    std::sort(fn.insns.begin(), fn.insns.end(), [](const DecodedInsn& a, const DecodedInsn& b) {
        return a.address < b.address;
    });
    return fn;
}

JumpTableInfo X86Lifter::resolve_jump_table(const loader::Ps4Binary& bin,
                                            uint64_t jmp_insn_addr,
                                            uint64_t table_vaddr,
                                            size_t max_entries) {
    JumpTableInfo info;
    info.jmp_insn_addr = jmp_insn_addr;
    info.table_vaddr = table_vaddr;

    for (size_t i = 0; i < max_entries; ++i) {
        try {
            const auto bytes = bin.read_vaddr(table_vaddr + i * sizeof(uint64_t), sizeof(uint64_t));
            uint64_t target = 0;
            std::memcpy(&target, bytes.data(), sizeof(target));
            const auto* seg = bin.find_segment_for_vaddr(target);
            if (!seg || !seg->is_executable()) {
                break;
            }
            info.targets.push_back(target);
        } catch (...) {
            break;
        }
    }
    return info;
}

CoverageReport X86Lifter::analyze_coverage(const loader::Ps4Binary& bin,
                                           const loader::NidResolver& resolver) {
    CoverageReport rep;
    const auto functions = lift_program(bin);
    rep.function_count = functions.size();
    std::array<size_t, 256> opcode_counts{};
    std::array<size_t, 8> ff_extensions{};
    std::array<size_t, 256> opcode_after_66{};
    std::array<size_t, 256> opcode_after_0f{};
    std::array<size_t, 256> opcode_after_0f38{};
    std::array<size_t, 256> opcode_after_48{};
    std::array<size_t, 8> extensions_after_48_83{};

    for (const auto& fn : functions) {
        for (const auto& insn : fn.insns) {
            rep.total_insns++;
            if (insn.kind == OpKind::Unknown) {
                rep.unknown_insns++;
                const auto* seg = bin.find_segment_for_vaddr(insn.address);
                if (seg && insn.address >= seg->vaddr) {
                    const uint64_t offset = insn.address - seg->vaddr;
                    if (offset < seg->data.size()) {
                        const uint8_t opcode = seg->data[static_cast<size_t>(offset)];
                        ++opcode_counts[opcode];
                        if (opcode == 0xFF && offset + 1 < seg->data.size()) {
                            ++ff_extensions[(seg->data[static_cast<size_t>(offset + 1)] >> 3) & 7];
                        }
                        if (opcode == 0x66 && offset + 1 < seg->data.size()) {
                            ++opcode_after_66[seg->data[static_cast<size_t>(offset + 1)]];
                        }
                        if (opcode == 0x0F && offset + 1 < seg->data.size()) {
                            const uint8_t next = seg->data[static_cast<size_t>(offset + 1)];
                            ++opcode_after_0f[next];
                            if (next == 0x38 && offset + 2 < seg->data.size()) {
                                ++opcode_after_0f38[seg->data[static_cast<size_t>(offset + 2)]];
                            }
                        }
                        if (opcode == 0x48 && offset + 1 < seg->data.size()) {
                            const uint8_t next = seg->data[static_cast<size_t>(offset + 1)];
                            ++opcode_after_48[next];
                            if (next == 0x83 && offset + 2 < seg->data.size()) {
                                ++extensions_after_48_83[(seg->data[static_cast<size_t>(offset + 2)] >> 3) & 7];
                            }
                        }
                    }
                }
            } else {
                rep.decoded_insns++;
            }
        }
    }

    for (size_t opcode = 0; opcode < opcode_counts.size(); ++opcode) {
        if (opcode_counts[opcode] != 0) {
            rep.unknown_opcode_counts.emplace_back(static_cast<uint8_t>(opcode), opcode_counts[opcode]);
        }
    }
    std::sort(rep.unknown_opcode_counts.begin(), rep.unknown_opcode_counts.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t extension = 0; extension < ff_extensions.size(); ++extension) {
        if (ff_extensions[extension] != 0) {
            rep.unknown_ff_extensions.emplace_back(static_cast<uint8_t>(extension), ff_extensions[extension]);
        }
    }
    std::sort(rep.unknown_ff_extensions.begin(), rep.unknown_ff_extensions.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t opcode = 0; opcode < opcode_after_66.size(); ++opcode) {
        if (opcode_after_66[opcode] != 0) {
            rep.unknown_66_next_bytes.emplace_back(static_cast<uint8_t>(opcode), opcode_after_66[opcode]);
        }
    }
    std::sort(rep.unknown_66_next_bytes.begin(), rep.unknown_66_next_bytes.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t opcode = 0; opcode < opcode_after_0f.size(); ++opcode) {
        if (opcode_after_0f[opcode] != 0) {
            rep.unknown_0f_next_bytes.emplace_back(static_cast<uint8_t>(opcode), opcode_after_0f[opcode]);
        }
    }
    std::sort(rep.unknown_0f_next_bytes.begin(), rep.unknown_0f_next_bytes.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t opcode = 0; opcode < opcode_after_0f38.size(); ++opcode) {
        if (opcode_after_0f38[opcode] != 0) {
            rep.unknown_0f38_next_bytes.emplace_back(static_cast<uint8_t>(opcode), opcode_after_0f38[opcode]);
        }
    }
    std::sort(rep.unknown_0f38_next_bytes.begin(), rep.unknown_0f38_next_bytes.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t opcode = 0; opcode < opcode_after_48.size(); ++opcode) {
        if (opcode_after_48[opcode] != 0) {
            rep.unknown_48_next_bytes.emplace_back(static_cast<uint8_t>(opcode), opcode_after_48[opcode]);
        }
    }
    std::sort(rep.unknown_48_next_bytes.begin(), rep.unknown_48_next_bytes.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });
    for (size_t extension = 0; extension < extensions_after_48_83.size(); ++extension) {
        if (extensions_after_48_83[extension] != 0) {
            rep.unknown_48_83_extensions.emplace_back(static_cast<uint8_t>(extension), extensions_after_48_83[extension]);
        }
    }
    std::sort(rep.unknown_48_83_extensions.begin(), rep.unknown_48_83_extensions.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.second != rhs.second ? lhs.second > rhs.second : lhs.first < rhs.first;
              });

    std::map<std::pair<uint8_t, uint8_t>, NidContextCoverage> nid_contexts;
    for (const auto& sym : bin.symbols) {
        if (!sym.is_imported || sym.name.empty()) continue;
        rep.imported_symbols++;
        if (sym.has_import_context) rep.imports_with_context++;
        const bool resolved = resolver.resolve_symbol(sym.name).has_value();
        if (sym.has_import_context) {
            auto& context = nid_contexts[{sym.import_module_index, sym.import_library_index}];
            context.module_index = sym.import_module_index;
            context.library_index = sym.import_library_index;
            if (auto module = bin.dynamic_info.import_module_names.find(sym.import_module_index);
                module != bin.dynamic_info.import_module_names.end()) {
                context.module_name = module->second;
            }
            if (auto library = bin.dynamic_info.import_library_names.find(sym.import_library_index);
                library != bin.dynamic_info.import_library_names.end()) context.library_name = library->second;
            ++context.imports;
            if (resolved) ++context.resolved;
            else ++context.unresolved;
        }
        if (resolved) {
            rep.resolved_nids++;
        } else {
            rep.missing_nids.push_back(sym.name);
        }
    }
    for (const auto& [key, context] : nid_contexts) {
        (void)key;
        rep.nid_contexts.push_back(context);
    }
    std::sort(rep.nid_contexts.begin(), rep.nid_contexts.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.unresolved != rhs.unresolved ? lhs.unresolved > rhs.unresolved
             : lhs.imports != rhs.imports ? lhs.imports > rhs.imports
             : lhs.module_index < rhs.module_index;
    });

    return rep;
}

std::vector<LiftedFunction> X86Lifter::lift_program(const loader::Ps4Binary& bin) {
    std::unordered_map<uint64_t, std::string> sym_names;
    for (const auto& s : bin.symbols) {
        if (s.address != 0 && !s.is_imported && !s.name.empty()) {
            sym_names[s.address] = s.name;
        }
    }

    std::vector<LiftedFunction> out;
    std::unordered_set<uint64_t> visited;
    std::unordered_set<uint64_t> function_starts;
    std::queue<uint64_t> worklist;
    std::queue<uint64_t> pending_branches;
    std::unordered_set<uint64_t> queued_branches;

    auto push_seed = [&](uint64_t addr) {
        if (addr == 0 || visited.count(addr) || visited.size() >= 20480) return;
        const auto* seg = bin.find_segment_for_vaddr(addr);
        if (seg && seg->is_executable()) {
            visited.insert(addr);
            worklist.push(addr);
        }
    };

    const std::unordered_set<uint64_t> startups(bin.startup_functions.begin(), bin.startup_functions.end());
    function_starts.insert(bin.entry_point);
    function_starts.insert(bin.startup_functions.begin(), bin.startup_functions.end());
    function_starts.insert(bin.additional_entry_points.begin(), bin.additional_entry_points.end());
    for (const auto& symbol : bin.symbols) {
        if (!symbol.is_imported && symbol.address != 0) function_starts.insert(symbol.address);
    }
    std::unordered_map<uint64_t, uint64_t> startup_pointers;
    {
        for (const auto& rel : bin.relocations) {
            if (rel.type != loader::R_X86_64_RELATIVE || rel.addend <= 0) continue;
            const auto* target = bin.find_segment_for_vaddr(static_cast<uint64_t>(rel.addend));
            if (target && target->is_executable()) {
                startup_pointers.emplace(rel.offset, static_cast<uint64_t>(rel.addend));
                function_starts.insert(static_cast<uint64_t>(rel.addend));
            }
        }
    }

    std::unordered_set<uint64_t> once_slots;
    for (const auto& rel : bin.relocations) {
        if (rel.symbol_name == "DiGVep5yB5w" || rel.symbol_name.rfind("DiGVep5yB5w#", 0) == 0 ||
            rel.symbol_name.rfind("_ZSt13_Execute_once", 0) == 0)
            once_slots.insert(rel.offset);
    }
    auto is_once_thunk = [&](uint64_t addr) {
        const auto* seg = bin.find_segment_for_vaddr(addr);
        if (!seg || !seg->is_executable()) return false;
        const auto off = static_cast<size_t>(addr - seg->vaddr);
        if (off > seg->data.size() || seg->data.size() - off < 6) return false;
        const auto* code = seg->data.data() + off;
        if (code[0] != 0xFF || code[1] != 0x25) return false;
        int32_t disp = 0;
        std::memcpy(&disp, code + 2, sizeof(disp));
        return once_slots.count(addr + 6 + static_cast<int64_t>(disp)) != 0;
    };
    push_seed(bin.entry_point);
    for (const auto addr : bin.startup_functions) push_seed(addr);
    for (const auto addr : bin.additional_entry_points) push_seed(addr);
    size_t symbol_index = 0;
    size_t relocation_index = 0;
    while (!worklist.empty() || (visited.size() < 20480 && (!pending_branches.empty() ||
           symbol_index < bin.symbols.size() || relocation_index < bin.relocations.size()))) {
        // Follow direct calls before spending the budget on speculative seeds.
        if (worklist.empty() && !pending_branches.empty()) {
            const uint64_t branch = pending_branches.front();
            pending_branches.pop();
            if (!visited.count(branch)) {
                push_seed(branch);
            }
        }
        if (worklist.empty() && symbol_index < bin.symbols.size()) {
            const auto& symbol = bin.symbols[symbol_index++];
            if (!symbol.is_imported) push_seed(symbol.address);
        }
        if (worklist.empty() && symbol_index >= bin.symbols.size() &&
            relocation_index < bin.relocations.size()) {
            const auto& r = bin.relocations[relocation_index++];
            if (!r.sce_dynamic && r.type == loader::R_X86_64_RELATIVE && r.addend > 0)
                push_seed(static_cast<uint64_t>(r.addend));
        }
        if (worklist.empty()) continue;
        const uint64_t addr = worklist.front();
        worklist.pop();

        const auto* seg = bin.find_segment_for_vaddr(addr);
        if (!seg || !seg->is_executable()) {
            continue;
        }
        const size_t off = static_cast<size_t>(addr - seg->vaddr);
        if (off >= seg->data.size()) {
            continue;
        }

        std::string name;
        if (addr == bin.entry_point) {
            name = "ps4_entry";
        } else if (auto it = sym_names.find(addr); it != sym_names.end()) {
            name = it->second;
        } else {
            name = hex_fn_name(addr);
        }
        if (addr != bin.entry_point) {
            name = cpp_fn_name(name, addr);
        }

        const size_t function_limit = 16384;
        const auto* code = seg->data.data() + off;
        const size_t code_size = seg->data.size() - off;
        const auto probe = lift_function(name, code, code_size, addr,
                                         std::min<size_t>(function_limit, 4096), &function_starts);
        for (const auto& insn : probe.insns) {
            if (insn.kind == OpKind::CallRel32) function_starts.insert(insn.target_addr);
        }
        LiftedFunction fn = lift_function(name, code, code_size, addr, function_limit, &function_starts);
        // Seed constructor tables referenced by code that calls through a register.
        // Both the start and one-past-the-end addresses occur in startup loops.
        const bool calls_indirectly = std::any_of(fn.insns.begin(), fn.insns.end(),
            [](const auto& insn) { return insn.kind == OpKind::CallReg; });
        if (calls_indirectly && (addr == bin.init_function || startups.count(addr))) {
            for (const auto& insn : fn.insns) {
                if (insn.kind != OpKind::LeaRegRipRel) continue;
                const uint64_t base = insn.target_addr;
                std::vector<uint64_t> targets;
                for (uint64_t slot = base; targets.size() < 4096; slot += 8) {
                    const auto it = startup_pointers.find(slot);
                    if (it == startup_pointers.end()) break;
                    targets.push_back(it->second);
                }
                if (base >= 8) {
                    for (uint64_t slot = base - 8; targets.size() < 4096; slot -= 8) {
                        const auto it = startup_pointers.find(slot);
                        if (it == startup_pointers.end()) break;
                        targets.push_back(it->second);
                        if (slot < 8) break;
                    }
                }
                if (targets.size() >= 2) for (const auto target : targets) push_seed(target);
            }
        }
        for (size_t i = 0; i < fn.insns.size(); ++i) {
            const auto& insn = fn.insns[i];
            // Legacy PRX startup walks a contiguous constructor table backwards.
            if (startups.count(addr) && insn.kind == OpKind::LeaRegRipRel) {
                uint64_t slot = insn.target_addr;
                for (size_t count = 0; count < 4096; ++count) {
                    const auto it = startup_pointers.find(slot);
                    if (it == startup_pointers.end()) break;
                    push_seed(it->second);
                    if (slot < 8) break;
                    slot -= 8;
                }
            }
            if (addr == bin.entry_point && insn.kind == OpKind::LeaRegRipRel &&
                (insn.dst_reg == 7 || insn.dst_reg == 6 || insn.dst_reg == 2 ||
                 insn.dst_reg == 1 || insn.dst_reg == 8 || insn.dst_reg == 9) &&
                i + 1 < fn.insns.size()) {
                const auto& next = fn.insns[i + 1];
                if (next.address == insn.address + insn.length &&
                    (next.kind == OpKind::CallRel32 || next.kind == OpKind::CallReg ||
                     next.kind == OpKind::CallMemDisp || next.kind == OpKind::CallRipRelMem))
                    push_seed(insn.target_addr);
            }
            // Discover callbacks passed to _Execute_once without seeding arbitrary
            // addresses that may point into executable data or instructions.
            if (insn.kind == OpKind::LeaRegRipRel && insn.dst_reg == 6) {
                for (size_t j = i + 1; j < fn.insns.size() && j <= i + 8; ++j) {
                    const auto& next = fn.insns[j];
                    if (next.kind == OpKind::CallRel32) {
                        if (is_once_thunk(next.target_addr)) push_seed(insn.target_addr);
                        break;
                    }
                    if (next.kind >= OpKind::JmpRel && next.kind <= OpKind::LoopneRel) break;
                }
            }
            const bool branch_target = insn.kind >= OpKind::JmpRel && insn.kind <= OpKind::LoopneRel;
            if (branch_target && !visited.count(insn.target_addr) && queued_branches.insert(insn.target_addr).second) {
                const auto* target_seg = bin.find_segment_for_vaddr(insn.target_addr);
                if (target_seg && target_seg->is_executable()) pending_branches.push(insn.target_addr);
            }
            if (insn.kind == OpKind::CallRel32) {
                function_starts.insert(insn.target_addr);
                push_seed(insn.target_addr);
            }
        }
        out.push_back(std::move(fn));
    }

    return out;
}

} // namespace ps4::lifter
