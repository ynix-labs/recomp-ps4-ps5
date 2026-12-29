#include "emitter/cpp_emitter.hpp"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

namespace fs = std::filesystem;

namespace ps4::emitter {

namespace {

void write_generated_unit(const fs::path& path, const std::string& source) {
    std::ifstream previous(path);
    if (previous) {
        const std::string contents((std::istreambuf_iterator<char>(previous)), std::istreambuf_iterator<char>());
        if (contents == source) return;
    }
    previous.close();
    std::ofstream output(path);
    if (!output) throw std::runtime_error("Failed to create generated function unit");
    output << source;
}

std::string hex64(uint64_t v) {
    std::ostringstream ss;
    ss << "0x" << std::hex << std::uppercase << v;
    return ss.str();
}

std::string label_for(uint64_t addr) {
    std::ostringstream ss;
    ss << "loc_" << std::hex << std::nouppercase << addr;
    return ss.str();
}

bool is_branch(lifter::OpKind kind) {
    using lifter::OpKind;
    return kind == OpKind::JmpRel || kind == OpKind::JeRel || kind == OpKind::JneRel ||
           kind == OpKind::JlRel  || kind == OpKind::JgeRel || kind == OpKind::JleRel ||
           kind == OpKind::JgRel  || kind == OpKind::JbRel  || kind == OpKind::JaeRel ||
           kind == OpKind::JbeRel || kind == OpKind::JaRel || kind == OpKind::JccRel ||
           kind == OpKind::JrcxzRel || kind == OpKind::LoopRel ||
           kind == OpKind::LoopeRel || kind == OpKind::LoopneRel;
}

const char* cond_expr(int64_t cc) {
    switch (cc & 0x0F) {
        case 0x0: return "ctx.of";
        case 0x1: return "!ctx.of";
        case 0x2: return "ctx.cf";
        case 0x3: return "!ctx.cf";
        case 0x4: return "ctx.zf";
        case 0x5: return "!ctx.zf";
        case 0x6: return "(ctx.cf || ctx.zf)";
        case 0x7: return "(!ctx.cf && !ctx.zf)";
        case 0x8: return "ctx.sf";
        case 0x9: return "!ctx.sf";
        case 0xA: return "ctx.pf";
        case 0xB: return "!ctx.pf";
        case 0xC: return "(ctx.sf != ctx.of)";
        case 0xD: return "(ctx.sf == ctx.of)";
        case 0xE: return "(ctx.zf || (ctx.sf != ctx.of))";
        case 0xF: return "(!ctx.zf && (ctx.sf == ctx.of))";
        default:  return "false";
    }
}

std::string sib_addr_expr(uint8_t base, uint8_t index, uint8_t scale, int64_t disp) {
    std::ostringstream ss;
    bool has_term = false;
    if (base != 0xFF) {
        ss << "ctx.regs[" << static_cast<int>(base) << "]";
        has_term = true;
    }
    if (index != 4) {
        if (has_term) ss << " + ";
        ss << "ctx.regs[" << static_cast<int>(index) << "] * " << static_cast<int>(scale) << "ULL";
        has_term = true;
    }
    if (has_term) ss << " + ";
    ss << "static_cast<int64_t>(" << disp << "LL)";
    return ss.str();
}

std::string mem_addr_expr(uint8_t base, uint8_t mem_index, uint8_t mem_scale, int64_t disp) {
    if (mem_index != 4) {
        return sib_addr_expr(base, mem_index, mem_scale, disp);
    }
    std::ostringstream ss;
    ss << "ctx.regs[" << static_cast<int>(base) << "] + static_cast<int64_t>(" << disp << "LL)";
    return ss.str();
}

} // namespace

std::string CppEmitter::emit_function_cpp(
    const lifter::LiftedFunction& fn,
    const std::unordered_map<uint64_t, std::string>& call_targets,
    const std::vector<loader::EarlyGlobalPublication>& early_global_publications,
    const std::vector<loader::EarlyCallMove>& early_call_moves) {

    if (fn.truncated) {
        std::string addresses;
        const size_t begin = fn.insns.size() > 8 ? fn.insns.size() - 8 : 0;
        for (size_t i = begin; i < fn.insns.size(); ++i) {
            addresses += (addresses.empty() ? "" : ",") + hex64(fn.insns[i].address);
        }
        throw std::runtime_error("Refusing to emit truncated lifted function " + fn.name +
                                 " at " + hex64(fn.start_addr) + " (" +
                                 std::to_string(fn.insns.size()) + " instructions, last=" +
                                 (fn.insns.empty() ? std::string("none") :
                                  hex64(fn.insns.back().address)) + ", tail=" + addresses + ")");
    }

    using lifter::OpKind;

    std::unordered_set<uint64_t> local_labels;
    std::unordered_set<uint64_t> instruction_addresses;
    std::unordered_map<uint64_t, uint64_t> next_instruction_addresses;
    for (size_t i = 0; i < fn.insns.size(); ++i) {
        instruction_addresses.insert(fn.insns[i].address);
        if (i + 1 < fn.insns.size())
            next_instruction_addresses[fn.insns[i].address] = fn.insns[i + 1].address;
    }
    for (const auto& insn : fn.insns) {
        if (is_branch(insn.kind) && instruction_addresses.count(insn.target_addr)) {
            local_labels.insert(insn.target_addr);
        }
        const bool conditional = insn.kind != lifter::OpKind::JmpRel && is_branch(insn.kind);
        const bool call = insn.kind == lifter::OpKind::CallRel32 ||
                          insn.kind == lifter::OpKind::CallRipRelMem;
        const uint64_t fallthrough = insn.address + insn.length;
        const auto next = next_instruction_addresses.find(insn.address);
        if ((conditional || call) && instruction_addresses.count(fallthrough) &&
            next != next_instruction_addresses.end() && next->second != fallthrough) {
            local_labels.insert(fallthrough);
        }
    }
    std::unordered_map<uint64_t, const lifter::JumpTableInfo*> jt_by_addr;
    for (const auto& jt : fn.jump_tables) {
        jt_by_addr[jt.jmp_insn_addr] = &jt;
        for (uint64_t t : jt.targets) {
            if (instruction_addresses.count(t)) local_labels.insert(t);
        }
    }

    std::ostringstream out;
    out << "void " << fn.name << "(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace& mem) {\n";
    out << "    (void)mem;\n";

    for (const auto& insn : fn.insns) {
        if (local_labels.count(insn.address)) {
            out << label_for(insn.address) << ":\n";
        }
        out << "    mem.set_guest_pc(" << hex64(insn.address) << "ULL);\n";
        out << "    // " << hex64(insn.address) << ": " << insn.raw_mnemonic << "\n";

        switch (insn.kind) {
            case OpKind::Nop:
                break;
            case OpKind::Ud2:
                out << "    throw std::runtime_error(\"Guest UD2 at " << hex64(insn.address) << "\");\n";
                break;
            case OpKind::VexExtractpsReg:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].u32[" << (insn.imm & 3) << "];\n";
                break;
            case OpKind::VexExtractpsMem: {
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    mem.write32(" << addr << ", ctx.xmm[" << static_cast<int>(insn.src_reg)
                    << "].u32[" << (insn.imm & 3) << "]);\n";
                break;
            }
            case OpKind::VexPextrbRegImm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].u8[" << (insn.imm & 0x0F) << "];\n";
                break;
            case OpKind::VexPextrbMemImm: {
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    mem.write8(" << addr << ", ctx.xmm[" << static_cast<int>(insn.src_reg)
                    << "].u8[" << (insn.imm & 0x0F) << "]);\n";
                break;
            }
            case OpKind::VexBextrReg:
            case OpKind::VexBextrMem: {
                const bool is64 = insn.is_64bit;
                const int width = is64 ? 64 : 32;
                const char* source_type = is64 ? "uint64_t" : "uint32_t";
                out << "    { const " << source_type << " source = ";
                if (insn.kind == OpKind::VexBextrReg) {
                    out << "static_cast<" << source_type << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                } else {
                    const std::string addr = insn.src_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                        : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                    out << "mem." << (is64 ? "read64" : "read32") << "(" << addr << ");\n";
                }
                out << "      const uint32_t control = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.index_reg) << "]);\n";
                out << "      const unsigned start = control & 0xFFU, length = (control >> 8) & 0xFFU;\n";
                out << "      unsigned count = 0; uint64_t result = 0;\n";
                out << "      if (start < " << width << "U && length) { count = std::min<unsigned>(length, " << width << "U - start);\n";
                out << "        const uint64_t mask = count == 64 ? UINT64_MAX : ((uint64_t{1} << count) - 1);\n";
                out << "        result = (static_cast<uint64_t>(source) >> start) & mask; }\n";
                if (is64)
                    out << "      ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = result;\n";
                else
                    out << "      ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(result);\n";
                out << "      ctx.zf = (result == 0); }\n";
                break;
            }
            case OpKind::VexAndnReg:
            case OpKind::VexAndnMem: {
                const bool is64 = insn.is_64bit;
                const char* utype = is64 ? "uint64_t" : "uint32_t";
                out << "    { const " << utype << " source = ";
                if (insn.kind == OpKind::VexAndnReg) {
                    out << "static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                } else {
                    const std::string addr = insn.src_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                        : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                    out << "static_cast<" << utype << ">(mem.read" << (is64 ? "64" : "32") << "(" << addr << "));\n";
                }
                out << "      const " << utype << " result = static_cast<" << utype << ">(~ctx.regs[" << static_cast<int>(insn.index_reg)
                    << "]) & source; ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = result;\n"
                    << "      ctx.zf = (result == 0); ctx.sf = (result & " << (is64 ? "0x8000000000000000ULL" : "0x80000000U")
                    << ") != 0; ctx.cf = false; ctx.of = false; }\n";
                break;
            }
            case OpKind::Ret:
                out << "    return;\n";
                break;
            case OpKind::PushReg:
                out << "    mem.push64(ctx, ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n";
                break;
            case OpKind::PopReg:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = mem.pop64(ctx);\n";
                break;
            case OpKind::PushMem:
                out << "    mem.push64(ctx, mem.read64(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << "));\n";
                break;
            case OpKind::PushFlags:
                out << "    mem.push64(ctx, ctx.rflags());\n";
                break;
            case OpKind::PopMem:
                out << "    mem.write64(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", mem.pop64(ctx));\n";
                break;
            case OpKind::FxSaveMem:
            case OpKind::FxRestoreMem: {
                const std::string addr = insn.src_reg == 0xFF
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    mem." << (insn.kind == OpKind::FxSaveMem ? "fxsave" : "fxrstor")
                    << "(ctx, " << addr << ", " << (insn.is_64bit ? "true" : "false") << ");\n";
                break;
            }
            case OpKind::MovRegReg:
                if (insn.is_64bit) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.regs[" << static_cast<int>(insn.src_reg) << "];\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                }
                break;
            case OpKind::MovRegReg8: {
                const auto dst = static_cast<int>(insn.dst_reg);
                const auto src = static_cast<int>(insn.src_reg);
                const int dst_shift = insn.dst_byte_high ? 8 : 0;
                const int src_shift = insn.src_byte_high ? 8 : 0;
                out << "    ctx.regs[" << dst << "] = (ctx.regs[" << dst << "] & ~0x"
                    << (insn.dst_byte_high ? "FF00ULL" : "FFULL") << ") | (((ctx.regs[" << src
                    << "] >> " << src_shift << ") & 0xFFULL)";
                if (dst_shift != 0) out << " << 8";
                out << ");\n";
                break;
            }
            case OpKind::MovzxRegReg:
                if (insn.imm == 8) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint8_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint16_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                }
                break;
            case OpKind::MovsxRegReg: {
                const char* signed_t = (insn.imm == 8) ? "int8_t" : ((insn.imm == 16) ? "int16_t" : "int32_t");
                if (insn.is_64bit) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<"
                        << signed_t << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "])));\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(static_cast<int32_t>(static_cast<"
                        << signed_t << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "])));\n";
                }
                break;
            }
            case OpKind::MovzxRegRipMem:
                out << "    { uint64_t value = 0; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &value, " << static_cast<int>(insn.scale) << "); ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "] = value; }\n";
                break;
            case OpKind::MovsxSizedRegMem:
            case OpKind::MovsxSizedRipMem: {
                const char* type = insn.scale == 1 ? "int8_t" : "int16_t";
                const std::string addr = insn.kind == OpKind::MovsxSizedRipMem ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { " << type << " value{}; mem.read_bytes(" << addr << ", &value, " << int(insn.scale)
                    << "); ctx.regs[" << int(insn.dst_reg) << "] = "
                    << (insn.is_64bit ? "static_cast<uint64_t>(static_cast<int64_t>(value))" : "static_cast<uint32_t>(static_cast<int32_t>(value))")
                    << "; }\n";
                break;
            }
            case OpKind::MovsxRegMem:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(mem.read32("
                    << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << "))));\n";
                break;
            case OpKind::MovsxRegRipMem:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(mem.read32("
                    << hex64(insn.target_addr) << "ULL))));\n";
                break;
            case OpKind::MovRegImm64:
            case OpKind::MovRegImm32:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = " << static_cast<uint64_t>(insn.imm) << "ULL;\n";
                break;
            case OpKind::MovRegImm8:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = (ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "] & ~0x" << (insn.dst_byte_high ? "FF00ULL" : "FFULL")
                    << ") | (static_cast<uint64_t>(" << static_cast<uint64_t>(insn.imm) << "ULL)"
                    << (insn.dst_byte_high ? " << 8" : "") << ");\n";
                break;
            case OpKind::MovRegMemDisp:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = mem.read64(ctx.regs["
                    << static_cast<int>(insn.src_reg) << "] + static_cast<int64_t>(" << insn.imm << "LL));\n";
                break;
            case OpKind::MovRegFsZero:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = mem.read64(ctx.fs_base); // guest FS:[0]\n";
                break;
            case OpKind::MovMemDispReg:
                out << "    mem.write64(ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), ctx.regs["
                    << static_cast<int>(insn.src_reg) << "]);\n";
                break;
            case OpKind::MovRegRipMem:
                out << "    { uint64_t tmp = 0; mem.read_bytes(" << hex64(insn.target_addr) << "ULL, &tmp, "
                    << static_cast<int>(insn.scale) << "); ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ";
                if (insn.scale == 2) out << "(ctx.regs[" << static_cast<int>(insn.dst_reg) << "] & ~0xFFFFULL) | tmp";
                else out << "tmp";
                out << "; }\n";
                break;
            case OpKind::MovByteRegRipMem:
                out << "    { uint8_t tmp = 0; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &tmp, 1); ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = (ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "] & ~0x"
                    << (insn.dst_byte_high ? "FF00ULL" : "FFULL") << ") | (static_cast<uint64_t>(tmp)"
                    << (insn.dst_byte_high ? " << 8" : "") << "); }\n";
                break;
            case OpKind::MovRipMemReg:
                out << "    { const uint64_t tmp = ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "]" << (insn.src_byte_high ? " >> 8" : "") << "; mem.write_bytes(" << hex64(insn.target_addr) << "ULL, &tmp, "
                    << static_cast<int>(insn.scale) << "); }\n";
                break;
            case OpKind::LeaRegRipRel:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = " << (insn.is_64bit ? "" : "static_cast<uint32_t>(") << hex64(insn.target_addr) << "ULL" << (insn.is_64bit ? "" : ")") << ";\n";
                break;
            case OpKind::LeaRegBaseDisp:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ";
                if (!insn.is_64bit) out << "static_cast<uint32_t>(";
                out << "ctx.regs[" << static_cast<int>(insn.src_reg) << "] + static_cast<int64_t>(" << insn.imm << "LL)";
                if (!insn.is_64bit) out << ")";
                out << ";\n";
                break;
            case OpKind::MovRegMemSib: {
                const int width = insn.scale;
                out << "    { uint64_t value = 0; mem.read_bytes("
                    << sib_addr_expr(insn.src_reg, insn.index_reg, insn.mem_scale, insn.imm)
                    << ", &value, " << width << "); ctx.regs[" << int(insn.dst_reg) << "] = ";
                if (width == 1 || width == 2)
                    out << "(ctx.regs[" << int(insn.dst_reg) << "] & ~" << (width == 1 ? "0xFFULL" : "0xFFFFULL") << ") | ";
                out << "value; }\n";
                break;
            }
            case OpKind::MovMemSibReg:
                out << "    { const uint64_t value = ctx.regs[" << int(insn.src_reg) << "]; mem.write_bytes("
                    << sib_addr_expr(insn.dst_reg, insn.index_reg, insn.mem_scale, insn.imm)
                    << ", &value, " << int(insn.scale) << "); }\n";
                break;
            case OpKind::MovSizedRegMem: {
                const int sz = (insn.scale == 2) ? 2 : ((insn.scale == 4) ? 4 : 1);
                const std::string addr = (insn.index_reg != 4 || insn.src_reg == 0xFF)
                    ? sib_addr_expr(insn.src_reg, insn.index_reg, insn.mem_scale, insn.imm)
                    : "ctx.regs[" + std::to_string(static_cast<int>(insn.src_reg)) + "] + static_cast<int64_t>(" + std::to_string(insn.imm) + "LL)";
                out << "    { uint64_t tmp = 0; mem.read_bytes(" << addr << ", &tmp, " << sz << "); ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "] = tmp; }\n";
                break;
            }
            case OpKind::MovSizedMemReg: {
                const int sz = (insn.scale == 2) ? 2 : ((insn.scale == 4) ? 4 : 1);
                out << "    { const uint64_t tmp = ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "]; mem.write_bytes(ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &tmp, " << sz << "); }\n";
                break;
            }
            case OpKind::MovSegMem: {
                const std::string addr = insn.dst_reg == 0xFF
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    mem.write_bytes(" << addr << ", &ctx.segment_selectors["
                    << static_cast<int>(insn.src_reg) << "], 2);\n";
                break;
            }
            case OpKind::MovMemImm: {
                const int sz = insn.is_64bit ? 8 : ((insn.scale == 1 || insn.scale == 2) ? insn.scale : 4);
                out << "    { const int64_t val = static_cast<int64_t>(" << insn.imm << "LL); mem.write_bytes(";
                if (insn.target_addr != 0) {
                    out << hex64(insn.target_addr) << "ULL";
                } else {
                    out << mem_addr_expr(insn.dst_reg, insn.mem_index,
                                         insn.mem_scale, insn.mem_disp);
                }
                out << ", &val, " << sz << "); }\n";
                break;
            }
            case OpKind::LeaRegSib:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = "
                    << (insn.is_64bit ? "" : "static_cast<uint32_t>(") << sib_addr_expr(insn.src_reg, insn.index_reg, insn.scale, insn.imm) << (insn.is_64bit ? "" : ")") << ";\n";
                break;
            case OpKind::AddRegImm32:
                if (insn.is_64bit) {
                    out << "    { const uint64_t lhs = ctx.regs[" << static_cast<int>(insn.dst_reg) << "];\n"
                        << "      const uint64_t rhs = static_cast<uint64_t>(static_cast<int64_t>(" << insn.imm << "LL));\n"
                        << "      const uint64_t res = lhs + rhs; ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n"
                        << "      ctx.cf = res < lhs; ctx.zf = (res == 0); ctx.sf = (res >> 63) != 0;\n"
                        << "      ctx.of = (((lhs ^ res) & (rhs ^ res) & 0x8000000000000000ULL) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                } else {
                    out << "    { const uint32_t lhs = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n"
                        << "      const uint32_t rhs = static_cast<uint32_t>(" << insn.imm << "ULL);\n"
                        << "      const uint64_t wide = static_cast<uint64_t>(lhs) + rhs; const uint32_t res = static_cast<uint32_t>(wide);\n"
                        << "      ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n"
                        << "      ctx.cf = (wide >> 32) != 0; ctx.zf = (res == 0); ctx.sf = (res & 0x80000000U) != 0;\n"
                        << "      ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80000000U) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                }
                break;
            case OpKind::AddEaxImm32:
                out << "    {\n";
                out << "        const uint32_t lhs = static_cast<uint32_t>(ctx.regs[0]);\n";
                out << "        const uint32_t rhs = static_cast<uint32_t>(" << insn.imm << "ULL);\n";
                out << "        const uint64_t wide = static_cast<uint64_t>(lhs) + rhs;\n";
                out << "        const uint32_t res = static_cast<uint32_t>(wide);\n";
                out << "        ctx.regs[0] = res;\n";
                out << "        ctx.cf = (wide >> 32) != 0; ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (res & 0x80000000U) != 0;\n";
                out << "        ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80000000U) != 0);\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            case OpKind::AddAlImm8:
                out << "    { const uint8_t lhs = static_cast<uint8_t>(ctx.regs[0]);\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>(" << insn.imm << "ULL);\n"
                    << "      const uint16_t wide = static_cast<uint16_t>(lhs) + rhs;\n"
                    << "      const uint8_t res = static_cast<uint8_t>(wide);\n"
                    << "      ctx.regs[0] = (ctx.regs[0] & ~0xFFULL) | res;\n"
                    << "      ctx.cf = wide > 0xFF; ctx.zf = res == 0; ctx.sf = (res & 0x80U) != 0;\n"
                    << "      ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80U) != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            case OpKind::AddRaxImm32:
                out << "    { const uint64_t lhs = ctx.rax(); const uint64_t rhs = static_cast<uint64_t>(static_cast<int64_t>("
                    << insn.imm << "LL)); const uint64_t res = lhs + rhs; ctx.rax() = res;\n"
                    << "      ctx.cf = res < lhs; ctx.zf = res == 0; ctx.sf = (res >> 63) != 0;\n"
                    << "      ctx.of = (((lhs ^ res) & (rhs ^ res) & 0x8000000000000000ULL) != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 15)) & 1U) != 0; }\n";
                break;
            case OpKind::AddRegReg:
                if (insn.is_64bit) {
                    out << "    { const uint64_t lhs = ctx.regs[" << static_cast<int>(insn.dst_reg) << "];\n"
                        << "      const uint64_t rhs = ctx.regs[" << static_cast<int>(insn.src_reg) << "];\n"
                        << "      const uint64_t res = lhs + rhs; ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n"
                        << "      ctx.cf = res < lhs; ctx.zf = (res == 0); ctx.sf = (res >> 63) != 0;\n"
                        << "      ctx.of = (((lhs ^ res) & (rhs ^ res) & 0x8000000000000000ULL) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                } else {
                    out << "    { const uint32_t lhs = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n"
                        << "      const uint32_t rhs = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                        << "      const uint64_t wide = static_cast<uint64_t>(lhs) + rhs; const uint32_t res = static_cast<uint32_t>(wide);\n"
                        << "      ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n"
                        << "      ctx.cf = (wide >> 32) != 0; ctx.zf = (res == 0); ctx.sf = (res & 0x80000000U) != 0;\n"
                        << "      ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80000000U) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                }
                break;
            case OpKind::AddByteRegReg: {
                const int d = insn.dst_reg;
                const int s = insn.src_reg;
                const char* lhs = insn.dst_byte_high ? "((ctx.regs[D] >> 8) & 0xFFULL)" : "(ctx.regs[D] & 0xFFULL)";
                const char* rhs = insn.src_byte_high ? "((ctx.regs[S] >> 8) & 0xFFULL)" : "(ctx.regs[S] & 0xFFULL)";
                std::string lhs_expr(lhs), rhs_expr(rhs);
                lhs_expr.replace(lhs_expr.find('D'), 1, std::to_string(d));
                rhs_expr.replace(rhs_expr.find('S'), 1, std::to_string(s));
                out << "    { const uint8_t lhs = static_cast<uint8_t>(" << lhs_expr << ");\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>(" << rhs_expr << ");\n"
                    << "      const uint16_t wide = static_cast<uint16_t>(lhs) + rhs;\n"
                    << "      const uint8_t res = static_cast<uint8_t>(wide);\n"
                    << "      ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0x"
                    << (insn.dst_byte_high ? "FF00ULL" : "FFULL") << ") | (static_cast<uint64_t>(res)"
                    << (insn.dst_byte_high ? " << 8" : "") << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (static_cast<int8_t>(res) < 0); ctx.cf = (wide > 0xFF); }\n";
                break;
            }
            case OpKind::AddByteRegMem:
            case OpKind::AddByteMemReg: {
                const bool reg_dest = insn.kind == OpKind::AddByteRegMem;
                const int reg = reg_dest ? insn.dst_reg : insn.src_reg;
                const bool high = reg_dest ? insn.dst_byte_high : insn.src_byte_high;
                out << "    { uint8_t lhs = 0, rhs = 0;\n";
                if (reg_dest) {
                    out << "      mem.read_bytes(" << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << ", &rhs, 1);\n"
                        << "      lhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n";
                } else {
                    out << "      mem.read_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << ", &lhs, 1);\n"
                        << "      rhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n";
                }
                out << "      const uint16_t wide = static_cast<uint16_t>(lhs) + rhs;\n"
                    << "      const uint8_t res = static_cast<uint8_t>(wide);\n";
                if (reg_dest) {
                    out << "      ctx.regs[" << reg << "] = (ctx.regs[" << reg << "] & ~0x"
                        << (high ? "FF00ULL" : "FFULL") << ") | (static_cast<uint64_t>(res)"
                        << (high ? " << 8" : "") << ");\n";
                } else {
                    out << "      mem.write_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << ", &res, 1);\n";
                }
                out << "      ctx.zf = (res == 0); ctx.sf = (static_cast<int8_t>(res) < 0); ctx.cf = (wide > 0xFF); }\n";
                break;
            }
            case OpKind::AndByteRegReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                out << "    { const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << d << "] >> " << (insn.dst_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << s << "] >> " << (insn.src_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t res = static_cast<uint8_t>(lhs & rhs);\n"
                    << "      ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0x" << (insn.dst_byte_high ? "FF00ULL" : "FFULL")
                    << ") | (static_cast<uint64_t>(res)" << (insn.dst_byte_high ? " << 8" : "") << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AndByteRegMem:
            case OpKind::AndByteRegRipMem:
            case OpKind::AndByteMemReg:
            case OpKind::AndByteRipMemReg: {
                const bool reg_dest = insn.kind == OpKind::AndByteRegMem || insn.kind == OpKind::AndByteRegRipMem;
                const bool rip_mem = insn.kind == OpKind::AndByteRegRipMem || insn.kind == OpKind::AndByteRipMemReg;
                const std::string addr = rip_mem ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(reg_dest ? insn.src_reg : insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const int reg = reg_dest ? insn.dst_reg : insn.src_reg;
                const bool high = reg_dest ? insn.dst_byte_high : insn.src_byte_high;
                out << "    { uint8_t memv = 0; mem.read_bytes(" << addr << ", &memv, 1);\n";
                if (reg_dest) {
                    out << "      const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n"
                        << "      const uint8_t res = static_cast<uint8_t>(lhs & memv);\n"
                        << "      ctx.regs[" << reg << "] = (ctx.regs[" << reg << "] & ~0x" << (high ? "FF00ULL" : "FFULL")
                        << ") | (static_cast<uint64_t>(res)" << (high ? " << 8" : "") << ");\n";
                } else {
                    out << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n"
                        << "      const uint8_t res = static_cast<uint8_t>(memv & rhs); mem.write_bytes(" << addr << ", &res, 1);\n";
                }
                out << "      ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::OrByteRegReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                out << "    { const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << d << "] >> " << (insn.dst_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << s << "] >> " << (insn.src_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t res = static_cast<uint8_t>(lhs | rhs);\n"
                    << "      ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0x" << (insn.dst_byte_high ? "FF00ULL" : "FFULL")
                    << ") | (static_cast<uint64_t>(res)" << (insn.dst_byte_high ? " << 8" : "") << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::XorByteRegReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                const int d_shift = insn.dst_byte_high ? 8 : 0;
                const int s_shift = insn.src_byte_high ? 8 : 0;
                const char* d_mask = insn.dst_byte_high ? "FF00ULL" : "FFULL";
                out << "    { const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << d << "] >> " << d_shift << ") & 0xFF);\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << s << "] >> " << s_shift << ") & 0xFF);\n"
                    << "      const uint8_t res = static_cast<uint8_t>(lhs ^ rhs);\n"
                    << "      ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0x" << d_mask << ") | (static_cast<uint64_t>(res)"
                    << (insn.dst_byte_high ? " << 8" : "") << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::OrByteRegMem:
            case OpKind::OrByteRegRipMem:
            case OpKind::OrByteMemReg:
            case OpKind::OrByteRipMemReg: {
                const bool reg_dest = insn.kind == OpKind::OrByteRegMem || insn.kind == OpKind::OrByteRegRipMem;
                const bool rip_mem = insn.kind == OpKind::OrByteRegRipMem || insn.kind == OpKind::OrByteRipMemReg;
                const std::string addr = rip_mem ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(reg_dest ? insn.src_reg : insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const int reg = reg_dest ? insn.dst_reg : insn.src_reg;
                const bool high = reg_dest ? insn.dst_byte_high : insn.src_byte_high;
                out << "    { uint8_t memv = 0; mem.read_bytes(" << addr << ", &memv, 1);\n";
                if (reg_dest) {
                    out << "      const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n"
                        << "      const uint8_t res = static_cast<uint8_t>(lhs | memv);\n"
                        << "      ctx.regs[" << reg << "] = (ctx.regs[" << reg << "] & ~0x" << (high ? "FF00ULL" : "FFULL")
                        << ") | (static_cast<uint64_t>(res)" << (high ? " << 8" : "") << ");\n";
                } else {
                    out << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << reg << "] >> " << (high ? 8 : 0) << ") & 0xFF);\n"
                        << "      const uint8_t res = static_cast<uint8_t>(memv | rhs); mem.write_bytes(" << addr << ", &res, 1);\n";
                }
                out << "      ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AddMemReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t" : "int32_t";
                out << "    { uint64_t raw = 0;\n"
                    << "      mem.read_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &raw, " << bytes << ");\n"
                    << "      const " << utype << " lhs = static_cast<" << utype << ">(raw);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                    << "      const " << utype << " res = static_cast<" << utype << ">(lhs + rhs);\n"
                    << "      mem.write_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &res, " << bytes << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0); ctx.cf = (res < lhs); }\n";
                break;
            }
            case OpKind::OrMemReg:
            case OpKind::OrRipMemReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t" : "int32_t";
                const std::string address = insn.kind == OpKind::OrRipMemReg
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t raw = 0;\n"
                    << "      mem.read_bytes(" << address << ", &raw, " << bytes << ");\n"
                    << "      const " << utype << " lhs = static_cast<" << utype << ">(raw);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                    << "      const " << utype << " res = static_cast<" << utype << ">(lhs | rhs);\n"
                    << "      mem.write_bytes(" << address << ", &res, " << bytes << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0); ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AndMemReg:
            case OpKind::AndRipMemReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t" : "int32_t";
                const std::string address = insn.kind == OpKind::AndRipMemReg
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t raw = 0; mem.read_bytes(" << address << ", &raw, " << bytes << ");\n"
                    << "      const " << utype << " lhs = static_cast<" << utype << ">(raw);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                    << "      const " << utype << " res = static_cast<" << utype << ">(lhs & rhs);\n"
                    << "      mem.write_bytes(" << address << ", &res, " << bytes << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0);\n"
                    << "      ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::SubMemReg:
            case OpKind::SubRipMemReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t" : "int32_t";
                const char* sign = insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000U";
                const std::string address = insn.kind == OpKind::SubRipMemReg
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t raw = 0; mem.read_bytes(" << address << ", &raw, " << bytes << ");\n"
                    << "      const " << utype << " lhs = static_cast<" << utype << ">(raw);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                    << "      const " << utype << " res = static_cast<" << utype << ">(lhs - rhs);\n"
                    << "      mem.write_bytes(" << address << ", &res, " << bytes << ");\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0);\n"
                    << "      ctx.cf = (lhs < rhs); ctx.of = (((lhs ^ rhs) & (lhs ^ res) & " << sign << ") != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AddRegMem:
            case OpKind::AddRegRipMem:
            case OpKind::XorRegMem:
            case OpKind::XorRegRipMem:
            case OpKind::AndRegMem:
            case OpKind::AndRegRipMem:
            case OpKind::OrRegMem:
            case OpKind::OrRegRipMem:
            case OpKind::SubRegMem:
            case OpKind::CmpRegMem:
            case OpKind::CmpRegRipRel: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                out << "    {\n";
                out << "        uint64_t rhs = 0;\n";
                const std::string address = (insn.kind == OpKind::CmpRegRipRel ||
                                             insn.kind == OpKind::AndRegRipMem ||
                                             insn.kind == OpKind::OrRegRipMem ||
                                             insn.kind == OpKind::AddRegRipMem ||
                                             insn.kind == OpKind::XorRegRipMem)
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.imm);
                out << "        mem.read_bytes(" << address << ", &rhs, " << bytes << ");\n";
                if (insn.kind == OpKind::OrRegMem || insn.kind == OpKind::OrRegRipMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) | static_cast<" << utype << ">(rhs);\n";
                    out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n";
                    out << "        ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                    out << "        ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                } else if (insn.kind == OpKind::AndRegMem || insn.kind == OpKind::AndRegRipMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) & static_cast<" << utype << ">(rhs);\n";
                    out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n";
                    out << "        ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                    out << "        ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                } else if (insn.kind == OpKind::XorRegMem || insn.kind == OpKind::XorRegRipMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) ^ static_cast<" << utype << ">(rhs);\n";
                    out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n";
                    out << "        ctx.zf = (res == 0); ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                    out << "        ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                } else if (insn.kind == OpKind::AddRegMem || insn.kind == OpKind::AddRegRipMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) + static_cast<" << utype << ">(rhs);\n";
                    out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n";
                    out << "        ctx.zf = (res == 0);\n";
                    out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                } else if (insn.kind == OpKind::SubRegMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) - static_cast<" << utype << ">(rhs);\n";
                    out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = res;\n";
                    out << "        ctx.zf = (res == 0);\n";
                    out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                } else {
                    out << "        const " << utype << " lhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n";
                    out << "        const " << utype << " rval = static_cast<" << utype << ">(rhs);\n";
                    out << "        const " << utype << " res = static_cast<" << utype << ">(lhs - rval);\n";
                    out << "        ctx.zf = (res == 0);\n";
                    out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                    out << "        ctx.cf = (lhs < rval);\n";
                    out << "        const " << utype << " sign = " << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000U") << ";\n";
                    out << "        ctx.of = (((lhs ^ rval) & (lhs ^ res) & sign) != 0);\n";
                    out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::CmpMemImm:
            case OpKind::CmpMemImm8: {
                const bool is_8bit = (insn.kind == OpKind::CmpMemImm8);
                const int bytes = is_8bit ? 1 : (insn.scale == 2 ? 2 : (insn.is_64bit ? 8 : 4));
                const char* utype = is_8bit ? "uint8_t" : (insn.scale == 2 ? "uint16_t" : (insn.is_64bit ? "uint64_t" : "uint32_t"));
                const char* stype = is_8bit ? "int8_t"  : (insn.scale == 2 ? "int16_t" : (insn.is_64bit ? "int64_t" : "int32_t"));
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                const std::string address = insn.target_addr != 0
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "        mem.read_bytes(" << address << ", &raw, " << bytes << ");\n";
                out << "        const " << utype << " lhs = static_cast<" << utype << ">(raw);\n";
                out << "        const " << utype << " rhs = static_cast<" << utype << ">(static_cast<int64_t>(" << insn.imm << "LL));\n";
                out << "        ctx.zf = (lhs == rhs);\n";
                out << "        ctx.sf = (static_cast<" << stype << ">(lhs) < static_cast<" << stype << ">(rhs));\n";
                out << "        ctx.cf = (lhs < rhs);\n";
                out << "    }\n";
                break;
            }
            case OpKind::CmpMemReg:
            case OpKind::CmpRipReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* sign = insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL";
                const std::string address = insn.kind == OpKind::CmpRipReg
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t raw = 0; mem.read_bytes(" << address << ", &raw, " << bytes << ");\n"
                    << "      const " << utype << " lhs = static_cast<" << utype << ">(raw);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n"
                    << "      const " << utype << " res = static_cast<" << utype << ">(lhs - rhs);\n"
                    << "      ctx.zf = (res == 0); ctx.cf = (lhs < rhs); ctx.sf = (res & " << sign << ") != 0;\n"
                    << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & " << sign << ") != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::CmpRipImm: {
                if (insn.is_64bit) {
                    out << "    { const uint64_t lhs = mem.read64(" << hex64(insn.target_addr) << "ULL);\n"
                        << "      const uint64_t rhs = static_cast<uint64_t>(static_cast<int64_t>(" << insn.imm << "LL));\n"
                        << "      const uint64_t res = lhs - rhs;\n"
                        << "      ctx.zf = (res == 0); ctx.cf = (lhs < rhs); ctx.sf = (res >> 63) != 0;\n"
                        << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x8000000000000000ULL) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                } else {
                    out << "    { const uint32_t lhs = mem.read32(" << hex64(insn.target_addr) << "ULL);\n"
                        << "      const uint32_t rhs = static_cast<uint32_t>(static_cast<int32_t>(" << insn.imm << "LL));\n"
                        << "      const uint32_t res = lhs - rhs;\n"
                        << "      ctx.zf = (res == 0); ctx.cf = (lhs < rhs); ctx.sf = (res >> 31) != 0;\n"
                        << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80000000U) != 0);\n"
                        << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                }
                break;
            }
            case OpKind::XorByteRegImm: {
                out << "    { uint8_t v = static_cast<uint8_t>(ctx.regs[" << int(insn.dst_reg) << "]) ^ "
                    << int(static_cast<uint8_t>(insn.imm)) << "; ctx.regs[" << int(insn.dst_reg)
                    << "] = (ctx.regs[" << int(insn.dst_reg) << "] & ~0xffULL) | v; "
                    << "ctx.zf = v == 0; ctx.sf = (v & 0x80) != 0; ctx.cf = false; ctx.of = false; "
                    << "ctx.pf = ((0x9669U >> (v & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AluByteRegImm: {
                const int d = insn.dst_reg, shift = insn.dst_byte_high ? 8 : 0;
                const int imm = static_cast<uint8_t>(insn.imm);
                const char* op = insn.scale == 0 ? "+" : insn.scale == 1 ? "|" : insn.scale == 5 ? "-" : "^";
                out << "    { const uint8_t lhs = static_cast<uint8_t>(ctx.regs[" << d << "] >> " << shift << "); "
                    << "const uint8_t rhs = " << imm << "; const uint8_t res = static_cast<uint8_t>(lhs " << op << " rhs); "
                    << "ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~" << (shift ? "0xFF00ULL" : "0xFFULL")
                    << ") | (static_cast<uint64_t>(res) << " << shift << "); "
                    << "ctx.zf = res == 0; ctx.sf = (res & 0x80) != 0; ";
                if (insn.scale == 0)
                    out << "ctx.cf = static_cast<unsigned>(lhs) + rhs > 255; ctx.of = ((~(lhs ^ rhs) & (lhs ^ res) & 0x80) != 0); ";
                else if (insn.scale == 5)
                    out << "ctx.cf = lhs < rhs; ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80) != 0); ";
                else out << "ctx.cf = false; ctx.of = false; ";
                out << "ctx.pf = ((0x9669U >> (res & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::ShiftByteRegImm: {
                const int d = insn.dst_reg, shift = insn.dst_byte_high ? 8 : 0;
                const unsigned count = static_cast<unsigned>(insn.imm) & 31;
                if (!count) break;
                out << "    { const uint8_t lhs = static_cast<uint8_t>(ctx.regs[" << d << "] >> " << shift << "); ";
                if (insn.scale == 4)
                    out << "const uint8_t res = static_cast<uint8_t>(static_cast<uint32_t>(lhs) << " << count << "); ";
                else if (insn.scale == 5)
                    out << "const uint8_t res = static_cast<uint8_t>(static_cast<uint32_t>(lhs) >> " << count << "); ";
                else
                    out << "const uint8_t res = static_cast<uint8_t>(static_cast<int32_t>(static_cast<int8_t>(lhs)) >> " << count << "); ";
                out << "ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~" << (shift ? "0xFF00ULL" : "0xFFULL")
                    << ") | (static_cast<uint64_t>(res) << " << shift << "); ";
                if (count < 8) {
                    if (insn.scale == 4) out << "ctx.cf = ((lhs >> " << (8 - count) << ") & 1) != 0; ";
                    else out << "ctx.cf = ((lhs >> " << (count - 1) << ") & 1) != 0; ";
                }
                if (count == 1) {
                    if (insn.scale == 4) out << "ctx.of = ((res >> 7) ^ ctx.cf) != 0; ";
                    else if (insn.scale == 5) out << "ctx.of = (lhs & 0x80) != 0; ";
                    else out << "ctx.of = false; ";
                }
                out << "ctx.zf = res == 0; ctx.sf = (res & 0x80) != 0; ctx.pf = ((0x9669U >> (res & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::AndByteRegImm: {
                const int reg = insn.dst_reg, imm = static_cast<uint8_t>(insn.imm);
                out << "    { uint8_t v = static_cast<uint8_t>(ctx.regs[" << reg << "]" << (insn.dst_byte_high ? " >> 8" : "") << ") & " << imm << "; "
                    << "ctx.regs[" << reg << "] = (ctx.regs[" << reg << "] & ~" << (insn.dst_byte_high ? "0xff00ULL" : "0xffULL") << ") | (static_cast<uint64_t>(v)" << (insn.dst_byte_high ? " << 8" : "") << "); "
                    << "ctx.zf = v == 0; ctx.sf = (v & 0x80) != 0; ctx.cf = false; ctx.of = false; "
                    << "ctx.pf = ((0x9669U >> (v & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::CmpByteRegReg: {
                out << "    {\n        const uint8_t lhs = static_cast<uint8_t>(ctx.regs["
                    << int(insn.dst_reg) << "]" << (insn.dst_byte_high ? " >> 8" : "") << ");\n";
                out << "        const uint8_t rhs = static_cast<uint8_t>(ctx.regs["
                    << int(insn.src_reg) << "]" << (insn.src_byte_high ? " >> 8" : "") << ");\n";
                out << "        const uint8_t res = static_cast<uint8_t>(lhs - rhs);\n";
                out << "        ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = lhs < rhs;\n";
                out << "        ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80) != 0);\n";
                out << "        ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0;\n    }\n";
                break;
            }
            case OpKind::CmpRegImm8: {
                out << "    {\n";
                out << "        const uint8_t lhs = static_cast<uint8_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]" << (insn.dst_byte_high ? " >> 8" : "") << ");\n";
                out << "        const uint8_t rhs = static_cast<uint8_t>(static_cast<int64_t>(" << insn.imm << "LL));\n";
                out << "        const uint8_t res = static_cast<uint8_t>(lhs - rhs);\n";
                out << "        ctx.zf = (res == 0); ctx.sf = (res & 0x80) != 0; ctx.cf = lhs < rhs;\n";
                out << "        ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80) != 0);\n";
                out << "        ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            }
            case OpKind::AluMemImm:
            case OpKind::AluMemImm8:
            case OpKind::AluRipImm:
            case OpKind::AluRipImm8: {
                const bool is_8bit = (insn.kind == OpKind::AluMemImm8 || insn.kind == OpKind::AluRipImm8);
                const std::string address = (insn.kind == OpKind::AluRipImm || insn.kind == OpKind::AluRipImm8)
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const int bytes = is_8bit ? 1 : ((insn.is_64bit ? 8 : 4));
                const char* utype = is_8bit ? "uint8_t" : ((insn.is_64bit ? "uint64_t" : "uint32_t"));
                const char* stype = is_8bit ? "int8_t"  : ((insn.is_64bit ? "int64_t" : "int32_t"));
                const char* op_sym = "+";
                if (insn.scale == 1)      op_sym = "|";
                else if (insn.scale == 4) op_sym = "&";
                else if (insn.scale == 5) op_sym = "-";
                else if (insn.scale == 6) op_sym = "^";
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                if (insn.locked) {
                    out << "        raw = mem.atomic_alu(" << address << ", static_cast<uint64_t>(static_cast<int64_t>("
                        << insn.imm << "LL)), " << bytes << ", " << int(insn.scale) << ");\n";
                } else {
                    out << "        mem.read_bytes(" << address << ", &raw, " << bytes << ");\n";
                }
                out << "        const " << utype << " res = static_cast<" << utype << ">(raw) " << op_sym
                    << " static_cast<" << utype << ">(static_cast<int64_t>(" << insn.imm << "LL));\n";
                if (!insn.locked) out << "        mem.write_bytes(" << address << ", &res, " << bytes << ");\n";
                out << "        ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                out << "        const " << utype << " lhs = static_cast<" << utype << ">(raw), rhs = static_cast<" << utype
                    << ">(static_cast<int64_t>(" << insn.imm << "LL));\n";
                if (insn.raw_mnemonic == "inc" || insn.raw_mnemonic == "dec") {
                    if (insn.raw_mnemonic == "inc")
                        out << "        ctx.of = ((~(lhs ^ rhs) & (lhs ^ res)) & (uint64_t(1) << " << (bytes * 8 - 1) << ")) != 0;\n";
                    else
                        out << "        ctx.of = (((lhs ^ rhs) & (lhs ^ res)) & (uint64_t(1) << " << (bytes * 8 - 1) << ")) != 0;\n";
                } else if (insn.scale == 0) {
                    out << "        ctx.cf = res < lhs; ctx.of = ((~(lhs ^ rhs) & (lhs ^ res)) & (uint64_t(1) << "
                        << (bytes * 8 - 1) << ")) != 0;\n";
                } else if (insn.scale == 5) {
                    out << "        ctx.cf = lhs < rhs; ctx.of = (((lhs ^ rhs) & (lhs ^ res)) & (uint64_t(1) << "
                        << (bytes * 8 - 1) << ")) != 0;\n";
                } else out << "        ctx.cf = false; ctx.of = false;\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 15)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            }
            case OpKind::TestRegImm:
            case OpKind::TestRegImm8:
            case OpKind::TestMemImm:
            case OpKind::TestMemImm8: {
                const bool is_8bit = (insn.kind == OpKind::TestRegImm8 || insn.kind == OpKind::TestMemImm8);
                const bool is_reg  = (insn.kind == OpKind::TestRegImm  || insn.kind == OpKind::TestRegImm8);
                const int bytes = is_8bit ? 1 : (insn.is_16bit ? 2 : (insn.is_64bit ? 8 : 4));
                const char* utype = is_8bit ? "uint8_t" : (insn.is_16bit ? "uint16_t" : (insn.is_64bit ? "uint64_t" : "uint32_t"));
                const char* stype = is_8bit ? "int8_t"  : (insn.is_16bit ? "int16_t" : (insn.is_64bit ? "int64_t" : "int32_t"));
                out << "    {\n";
                if (is_reg) {
                    out << "        const " << utype << " lhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n";
                } else {
                    out << "        uint64_t raw = 0;\n";
                    out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.dst_reg)
                        << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &raw, " << bytes << ");\n";
                    out << "        const " << utype << " lhs = static_cast<" << utype << ">(raw);\n";
                }
                out << "        const " << utype << " rhs = static_cast<" << utype << ">(static_cast<int64_t>(" << insn.imm << "LL));\n";
                out << "        const " << utype << " res = lhs & rhs;\n";
                out << "        ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                out << "        ctx.cf = false;\n";
                out << "    }\n";
                break;
            }
            case OpKind::SubRegImm32:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] -= static_cast<uint64_t>(" << insn.imm << "LL);\n";
                break;
            case OpKind::SubRegReg: {
                const int dst = static_cast<int>(insn.dst_reg);
                const int src = static_cast<int>(insn.src_reg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* signbit = insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000U";
                out << "    { const " << utype << " lhs = static_cast<" << utype << ">(ctx.regs[" << dst << "]);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << src << "]);\n"
                    << "      const " << utype << " res = lhs - rhs; ctx.regs[" << dst << "] = res;\n"
                    << "      ctx.cf = (lhs < rhs); ctx.zf = (res == 0); ctx.sf = (res & " << signbit << ") != 0;\n"
                    << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & " << signbit << ") != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::SubByteRegReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                out << "    { const uint8_t lhs = static_cast<uint8_t>((ctx.regs[" << d << "] >> " << (insn.dst_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t rhs = static_cast<uint8_t>((ctx.regs[" << s << "] >> " << (insn.src_byte_high ? 8 : 0) << ") & 0xFF);\n"
                    << "      const uint8_t res = static_cast<uint8_t>(lhs - rhs); ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0x"
                    << (insn.dst_byte_high ? "FF00ULL" : "FFULL") << ") | (static_cast<uint64_t>(res)"
                    << (insn.dst_byte_high ? " << 8" : "") << ");\n"
                    << "      ctx.zf = res == 0; ctx.sf = (res & 0x80) != 0; ctx.cf = lhs < rhs;\n"
                    << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x80) != 0); ctx.pf = ((0x9669U >> (res & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::ImulRegReg:
            case OpKind::ImulRegMem:
            case OpKind::ImulRipMem: {
                const bool is_reg = insn.kind == OpKind::ImulRegReg;
                const bool is_mem = insn.kind == OpKind::ImulRegMem || insn.kind == OpKind::ImulRipMem;
                const std::string address = insn.kind == OpKind::ImulRipMem ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const int d = int(insn.dst_reg), s = int(insn.src_reg);
                if (insn.is_64bit) {
                    out << "    { const int64_t lhs = static_cast<int64_t>(ctx.regs[" << d << "]); int64_t rhs = ";
                    if (is_reg) out << "static_cast<int64_t>(ctx.regs[" << s << "])";
                    else out << "0";
                    out << ";";
                    if (is_mem) out << " uint64_t raw = 0; mem.read_bytes(" << address << ", &raw, 8); rhs = static_cast<int64_t>(raw);";
                    out << " const __int128 full = static_cast<__int128>(lhs) * rhs; const uint64_t result = static_cast<uint64_t>(full);\n"
                        << "      ctx.regs[" << d << "] = result; const bool overflow = full != static_cast<__int128>(static_cast<int64_t>(result)); ctx.cf = ctx.of = overflow; }\n";
                } else {
                    out << "    { const int32_t lhs = static_cast<int32_t>(ctx.regs[" << d << "]); int32_t rhs = ";
                    if (is_reg) out << "static_cast<int32_t>(ctx.regs[" << s << "])";
                    else out << "0";
                    out << ";";
                    if (is_mem) out << " uint32_t raw = 0; mem.read_bytes(" << address << ", &raw, 4); rhs = static_cast<int32_t>(raw);";
                    out << " const int64_t full = static_cast<int64_t>(lhs) * rhs; const uint32_t result = static_cast<uint32_t>(full);\n"
                        << "      ctx.regs[" << d << "] = result; const bool overflow = full != static_cast<int64_t>(static_cast<int32_t>(result)); ctx.cf = ctx.of = overflow; }\n";
                }
                break;
            }
            case OpKind::ImulRegRegImm:
                out << "    ctx.regs[" << int(insn.dst_reg) << "] = ";
                if (!insn.is_64bit) out << "static_cast<uint32_t>(";
                out << "ctx.regs[" << int(insn.src_reg) << "] * static_cast<uint64_t>(" << insn.imm << "LL)";
                if (!insn.is_64bit) out << ")";
                out << ";\n";
                break;
            case OpKind::ImulRegMemImm: {
                const std::string address = mem_addr_expr(
                    insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                if (insn.is_64bit) {
                    out << "    { int64_t raw = 0; mem.read_bytes(" << address
                        << ", &raw, 8); const __int128 full = static_cast<__int128>(raw) * "
                        << insn.imm << "LL; const uint64_t result = static_cast<uint64_t>(full);\n"
                        << "      ctx.regs[" << int(insn.dst_reg) << "] = result; "
                        << "const bool overflow = full != static_cast<__int128>(static_cast<int64_t>(result)); "
                        << "ctx.cf = ctx.of = overflow; }\n";
                } else {
                    out << "    { int32_t raw = 0; mem.read_bytes(" << address
                        << ", &raw, 4); const int64_t full = static_cast<int64_t>(raw) * "
                        << insn.imm << "LL; const uint32_t result = static_cast<uint32_t>(full);\n"
                        << "      ctx.regs[" << int(insn.dst_reg) << "] = result; "
                        << "const bool overflow = full != static_cast<int64_t>(static_cast<int32_t>(result)); "
                        << "ctx.cf = ctx.of = overflow; }\n";
                }
                break;
            }
            case OpKind::AndRegReg:
            case OpKind::OrRegReg:
            case OpKind::AndRegImm32:
            case OpKind::OrRegImm32: {
                const bool is_and = insn.kind == OpKind::AndRegReg || insn.kind == OpKind::AndRegImm32;
                const bool immediate = insn.kind == OpKind::AndRegImm32 || insn.kind == OpKind::OrRegImm32;
                const int d = insn.dst_reg;
                out << "    { const uint64_t value = ctx.regs[" << d << "] " << (is_and ? "&" : "|") << " ";
                if (immediate) out << "static_cast<uint64_t>(" << insn.imm << "LL)";
                else out << "ctx.regs[" << int(insn.src_reg) << "]";
                out << "; ctx.regs[" << d << "] = " << (insn.is_64bit ? "value" : "static_cast<uint32_t>(value)") << ";\n";
                out << "      const uint64_t result = ctx.regs[" << d << "]; ctx.zf = result == 0; ctx.sf = (result & "
                    << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL")
                    << ") != 0; ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(result) & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::XorRegImm32: {
                const int d = insn.dst_reg;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* signbit = insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000U";
                out << "    { const " << utype << " lhs = static_cast<" << utype << ">(ctx.regs[" << d << "]);\n"
                    << "      const " << utype << " rhs = static_cast<" << utype << ">(static_cast<int64_t>(" << insn.imm << "LL));\n"
                    << "      const " << utype << " res = lhs ^ rhs; ctx.regs[" << d << "] = res;\n"
                    << "      ctx.zf = (res == 0); ctx.sf = (res & " << signbit << ") != 0; ctx.cf = false; ctx.of = false;\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::ShlRegImm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] <<= " << insn.imm << ";\n";
                out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                break;
            case OpKind::ShrRegImm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] >>= " << insn.imm << ";\n";
                out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                break;
            case OpKind::SarRegImm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(static_cast<int64_t>(ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "]) >> " << insn.imm << ");\n";
                out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                break;
            case OpKind::RolRegImm:
            case OpKind::RorRegImm: {
                const char* fn = (insn.kind == OpKind::RolRegImm) ? "std::rotl" : "std::rotr";
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = " << fn
                    << "(static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "]), " << insn.imm << ");\n";
                break;
            }
            case OpKind::ShlRegCl:
            case OpKind::ShrRegCl:
            case OpKind::SarRegCl:
            case OpKind::RolRegCl:
            case OpKind::RorRegCl: {
                const int d = static_cast<int>(insn.dst_reg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                const unsigned mask = insn.is_64bit ? 63u : 31u;
                out << "    {\n";
                out << "        const int sh = static_cast<int>(ctx.rcx() & " << mask << "u);\n";
                if (insn.kind == OpKind::ShlRegCl) {
                    out << "        ctx.regs[" << d << "] = static_cast<" << utype << ">(ctx.regs[" << d << "]) << sh;\n";
                    out << "        ctx.zf = (ctx.regs[" << d << "] == 0);\n";
                } else if (insn.kind == OpKind::ShrRegCl) {
                    out << "        ctx.regs[" << d << "] = static_cast<" << utype << ">(ctx.regs[" << d << "]) >> sh;\n";
                    out << "        ctx.zf = (ctx.regs[" << d << "] == 0);\n";
                } else if (insn.kind == OpKind::SarRegCl) {
                    out << "        ctx.regs[" << d << "] = static_cast<" << utype << ">(static_cast<" << stype << ">(ctx.regs[" << d << "]) >> sh);\n";
                    out << "        ctx.zf = (ctx.regs[" << d << "] == 0);\n";
                } else {
                    const char* fn = (insn.kind == OpKind::RolRegCl) ? "std::rotl" : "std::rotr";
                    out << "        ctx.regs[" << d << "] = " << fn << "(static_cast<" << utype << ">(ctx.regs[" << d << "]), sh);\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::ShiftMemImm:
            case OpKind::ShiftMemCl: {
                const bool use_cl = (insn.kind == OpKind::ShiftMemCl);
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                const unsigned mask = insn.is_64bit ? 63u : 31u;
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                out << "        mem.read_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &raw, " << bytes << ");\n";
                out << "        const " << utype << " cur = static_cast<" << utype << ">(raw);\n";
                if (use_cl) {
                    out << "        const int sh = static_cast<int>(ctx.rcx() & " << mask << "u);\n";
                } else {
                    out << "        const int sh = static_cast<int>(" << insn.imm << "u & " << mask << "u);\n";
                }
                if (insn.scale == 4) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(cur << sh);\n";
                    out << "        ctx.zf = (res == 0);\n";
                } else if (insn.scale == 5) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(cur >> sh);\n";
                    out << "        ctx.zf = (res == 0);\n";
                } else if (insn.scale == 7) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(static_cast<" << stype << ">(cur) >> sh);\n";
                    out << "        ctx.zf = (res == 0);\n";
                } else {
                    const char* fn = (insn.scale == 0) ? "std::rotl" : "std::rotr";
                    out << "        const " << utype << " res = " << fn << "(cur, sh);\n";
                }
                out << "        mem.write_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &res, " << bytes << ");\n";
                out << "    }\n";
                break;
            }
            case OpKind::XorRegReg: {
                const int d = insn.dst_reg, r = insn.src_reg;
                out << "    { const uint64_t value = ctx.regs[" << d << "] ^ ctx.regs[" << r << "]; ctx.regs[" << d
                    << "] = " << (insn.is_64bit ? "value" : "static_cast<uint32_t>(value)") << ";\n";
                out << "      const uint64_t result = ctx.regs[" << d << "]; ctx.zf = result == 0; ctx.sf = (result & "
                    << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL")
                    << ") != 0; ctx.cf = false; ctx.of = false; ctx.pf = ((0x9669U >> (static_cast<uint8_t>(result) & 15)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::NotReg:
                if (insn.is_64bit) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ~ctx.regs[" << static_cast<int>(insn.dst_reg) << "];\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(~static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]));\n";
                }
                break;
            case OpKind::NegReg:
                if (insn.is_64bit) {
                    out << "    ctx.cf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] != 0);\n";
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(-static_cast<int64_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]));\n";
                    out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                    out << "    ctx.sf = (static_cast<int64_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) < 0);\n";
                } else {
                    out << "    ctx.cf = (static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) != 0);\n";
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(-static_cast<int32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]));\n";
                    out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                    out << "    ctx.sf = (static_cast<int32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) < 0);\n";
                }
                break;
            case OpKind::IncReg:
            case OpKind::DecReg: {
                const char* op_str = (insn.kind == OpKind::IncReg) ? "+ 1" : "- 1";
                if (insn.is_64bit) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.regs[" << static_cast<int>(insn.dst_reg) << "] " << op_str << ";\n";
                    out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                    out << "    ctx.sf = (static_cast<int64_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) < 0);\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint32_t>(static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) " << op_str << ");\n";
                    out << "    ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                    out << "    ctx.sf = (static_cast<int32_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) < 0);\n";
                }
                break;
            }
            case OpKind::IncMem:
            case OpKind::DecMem:
            case OpKind::NotMem:
            case OpKind::NegMem: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                out << "        mem.read_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &raw, " << bytes << ");\n";
                out << "        const " << utype << " cur = static_cast<" << utype << ">(raw);\n";
                if (insn.kind == OpKind::IncMem || insn.kind == OpKind::DecMem) {
                    const char* op_str = (insn.kind == OpKind::IncMem) ? "+ 1" : "- 1";
                    out << "        const " << utype << " res = static_cast<" << utype << ">(cur " << op_str << ");\n";
                    out << "        ctx.zf = (res == 0);\n";
                    out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                } else if (insn.kind == OpKind::NotMem) {
                    out << "        const " << utype << " res = static_cast<" << utype << ">(~cur);\n";
                } else {
                    out << "        ctx.cf = (cur != 0);\n";
                    out << "        const " << utype << " res = static_cast<" << utype << ">(-static_cast<" << stype << ">(cur));\n";
                    out << "        ctx.zf = (res == 0);\n";
                    out << "        ctx.sf = (static_cast<" << stype << ">(res) < 0);\n";
                }
                out << "        mem.write_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                    << ", &res, " << bytes << ");\n";
                out << "    }\n";
                break;
            }
            case OpKind::CdqCqo:
                if (insn.is_64bit) {
                    out << "    ctx.rdx() = (static_cast<int64_t>(ctx.rax()) < 0) ? ~0ULL : 0ULL;\n";
                } else {
                    out << "    ctx.rdx() = (static_cast<int32_t>(ctx.rax()) < 0) ? 0xFFFFFFFFULL : 0ULL;\n";
                }
                break;
            case OpKind::CbwCwdeCdqe:
                if (insn.scale == 8) {
                    out << "    ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(ctx.rax())));\n";
                } else if (insn.scale == 2) {
                    out << "    ctx.rax() = (ctx.rax() & ~0xFFFFULL) | static_cast<uint16_t>(static_cast<int16_t>(static_cast<int8_t>(ctx.rax())));\n";
                } else {
                    out << "    ctx.rax() = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(ctx.rax())));\n";
                }
                break;
            case OpKind::AdcRegReg:
            case OpKind::SbbRegReg:
            case OpKind::AdcRegImm32:
            case OpKind::SbbRegImm32: {
                const bool is_adc = (insn.kind == OpKind::AdcRegReg || insn.kind == OpKind::AdcRegImm32);
                const bool is_imm = (insn.kind == OpKind::AdcRegImm32 || insn.kind == OpKind::SbbRegImm32);
                const int d = static_cast<int>(insn.dst_reg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                const char* wtype = insn.is_64bit ? "unsigned __int128" : "uint64_t";
                const int shift = insn.is_64bit ? 64 : 32;
                out << "    {\n";
                out << "        const " << utype << " lhs = static_cast<" << utype << ">(ctx.regs[" << d << "]);\n";
                if (is_imm) {
                    out << "        const " << utype << " rhs = static_cast<" << utype << ">(static_cast<int64_t>(" << insn.imm << "LL));\n";
                } else {
                    out << "        const " << utype << " rhs = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                }
                out << "        const " << wtype << " c = ctx.cf ? 1 : 0;\n";
                if (is_adc) {
                    out << "        const " << wtype << " wide = static_cast<" << wtype << ">(lhs) + rhs + c;\n";
                    out << "        ctx.cf = ((wide >> " << shift << ") != 0);\n";
                    out << "        ctx.regs[" << d << "] = static_cast<" << utype << ">(wide);\n";
                } else {
                    out << "        const " << wtype << " sub = static_cast<" << wtype << ">(rhs) + c;\n";
                    out << "        ctx.cf = (static_cast<" << wtype << ">(lhs) < sub);\n";
                    out << "        ctx.regs[" << d << "] = static_cast<" << utype << ">(static_cast<" << wtype << ">(lhs) - sub);\n";
                }
                out << "        ctx.zf = (ctx.regs[" << d << "] == 0);\n";
                out << "        ctx.sf = (static_cast<" << stype << ">(ctx.regs[" << d << "]) < 0);\n";
                out << "    }\n";
                break;
            }
            case OpKind::DivReg:
            case OpKind::IdivReg: {
                const bool is_signed = (insn.kind == OpKind::IdivReg);
                const int d = static_cast<int>(insn.dst_reg);
                out << "    {\n";
                if (insn.is_64bit) {
                    const char* t128 = is_signed ? "__int128" : "unsigned __int128";
                    const char* t64  = is_signed ? "int64_t"  : "uint64_t";
                    out << "        const " << t128 << " dividend = (static_cast<" << t128 << ">(static_cast<" << t64
                        << ">(ctx.rdx())) << 64) | ctx.rax();\n";
                    out << "        const " << t64 << " divisor = static_cast<" << t64 << ">(ctx.regs[" << d << "]);\n";
                    out << "        if (divisor != 0) {\n";
                    out << "            ctx.rax() = static_cast<uint64_t>(static_cast<" << t64 << ">(dividend / divisor));\n";
                    out << "            ctx.rdx() = static_cast<uint64_t>(static_cast<" << t64 << ">(dividend % divisor));\n";
                    out << "        }\n";
                } else {
                    const char* t64 = is_signed ? "int64_t"  : "uint64_t";
                    const char* t32 = is_signed ? "int32_t"  : "uint32_t";
                    out << "        const " << t64 << " dividend = (static_cast<" << t64 << ">(static_cast<" << t32
                        << ">(ctx.rdx())) << 32) | static_cast<uint32_t>(ctx.rax());\n";
                    out << "        const " << t32 << " divisor = static_cast<" << t32 << ">(ctx.regs[" << d << "]);\n";
                    out << "        if (divisor != 0) {\n";
                    out << "            ctx.rax() = static_cast<uint32_t>(static_cast<" << t32 << ">(dividend / divisor));\n";
                    out << "            ctx.rdx() = static_cast<uint32_t>(static_cast<" << t32 << ">(dividend % divisor));\n";
                    out << "        }\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::MulReg:
            case OpKind::Imul1Reg: {
                const bool is_signed = (insn.kind == OpKind::Imul1Reg);
                const int d = static_cast<int>(insn.dst_reg);
                out << "    {\n";
                if (insn.is_64bit) {
                    const char* t128 = is_signed ? "__int128" : "unsigned __int128";
                    const char* t64  = is_signed ? "int64_t"  : "uint64_t";
                    out << "        const " << t128 << " prod = static_cast<" << t128 << ">(static_cast<" << t64
                        << ">(ctx.rax())) * static_cast<" << t64 << ">(ctx.regs[" << d << "]);\n";
                    out << "        ctx.rax() = static_cast<uint64_t>(prod);\n";
                    out << "        ctx.rdx() = static_cast<uint64_t>(prod >> 64);\n";
                } else {
                    const char* t64 = is_signed ? "int64_t"  : "uint64_t";
                    const char* t32 = is_signed ? "int32_t"  : "uint32_t";
                    out << "        const " << t64 << " prod = static_cast<" << t64 << ">(static_cast<" << t32
                        << ">(ctx.rax())) * static_cast<" << t32 << ">(ctx.regs[" << d << "]);\n";
                    out << "        ctx.rax() = static_cast<uint32_t>(prod);\n";
                    out << "        ctx.rdx() = static_cast<uint32_t>(prod >> 32);\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::ShldRegImm:
            case OpKind::ShldRegCl:
            case OpKind::ShrdRegImm:
            case OpKind::ShrdRegCl: {
                const bool is_shld = (insn.kind == OpKind::ShldRegImm || insn.kind == OpKind::ShldRegCl);
                const bool use_cl  = (insn.kind == OpKind::ShldRegCl  || insn.kind == OpKind::ShrdRegCl);
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                const int bits = insn.is_64bit ? 64 : 32;
                const unsigned mask = insn.is_64bit ? 63u : 31u;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                out << "    {\n";
                if (use_cl) {
                    out << "        const int sh = static_cast<int>(ctx.rcx() & " << mask << "u);\n";
                } else {
                    out << "        const int sh = static_cast<int>(" << insn.imm << "u & " << mask << "u);\n";
                }
                out << "        if (sh != 0) {\n";
                out << "            const " << utype << " dv = static_cast<" << utype << ">(ctx.regs[" << d << "]);\n";
                out << "            const " << utype << " sv = static_cast<" << utype << ">(ctx.regs[" << s << "]);\n";
                if (is_shld) {
                    out << "            ctx.regs[" << d << "] = (dv << sh) | (sv >> (" << bits << " - sh));\n";
                } else {
                    out << "            ctx.regs[" << d << "] = (dv >> sh) | (sv << (" << bits << " - sh));\n";
                }
                out << "        }\n";
                out << "        ctx.zf = (ctx.regs[" << d << "] == 0);\n";
                out << "    }\n";
                break;
            }
            case OpKind::BsfRegReg:
            case OpKind::BsrRegReg: {
                const bool is_bsf = (insn.kind == OpKind::BsfRegReg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const int bits = insn.is_64bit ? 64 : 32;
                out << "    {\n";
                out << "        const " << utype << " val = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                out << "        ctx.zf = (val == 0);\n";
                if (is_bsf) {
                    out << "        if (val != 0) ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(std::countr_zero(val));\n";
                } else {
                    out << "        if (val != 0) ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(" << (bits - 1) << " - std::countl_zero(val));\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::BtRegReg:
                out << "    ctx.cf = ((ctx.regs[" << static_cast<int>(insn.dst_reg) << "] >> (ctx.regs["
                    << static_cast<int>(insn.src_reg) << "] & " << (insn.is_64bit ? "63ULL" : "31ULL") << ")) & 1ULL) != 0;\n";
                break;
            case OpKind::BswapReg: {
                const int d = static_cast<int>(insn.dst_reg);
                out << "    {\n";
                if (insn.is_64bit) {
                    out << "        const uint64_t v = ctx.regs[" << d << "];\n";
                    out << "        ctx.regs[" << d << "] = ((v & 0x00000000000000FFULL) << 56) | ((v & 0x000000000000FF00ULL) << 40) |\n"
                        << "                          ((v & 0x0000000000FF0000ULL) << 24) | ((v & 0x00000000FF000000ULL) << 8) |\n"
                        << "                          ((v & 0x000000FF00000000ULL) >> 8)  | ((v & 0x0000FF0000000000ULL) >> 24) |\n"
                        << "                          ((v & 0x00FF000000000000ULL) >> 40) | ((v & 0xFF00000000000000ULL) >> 56);\n";
                } else {
                    out << "        const uint32_t v = static_cast<uint32_t>(ctx.regs[" << d << "]);\n";
                    out << "        ctx.regs[" << d << "] = ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) |\n"
                        << "                          ((v & 0x00FF0000u) >> 8)  | ((v & 0xFF000000u) >> 24);\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::PopcntRegReg:
            case OpKind::LzcntRegReg:
            case OpKind::TzcntRegReg: {
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* fn = (insn.kind == OpKind::PopcntRegReg)
                    ? "std::popcount"
                    : ((insn.kind == OpKind::LzcntRegReg) ? "std::countl_zero" : "std::countr_zero");
                out << "    {\n";
                out << "        const " << utype << " val = static_cast<" << utype << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                out << "        ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = static_cast<uint64_t>(" << fn << "(val));\n";
                if (insn.kind == OpKind::PopcntRegReg) {
                    out << "        ctx.zf = (val == 0);\n";
                    out << "        ctx.cf = false;\n";
                } else {
                    out << "        ctx.zf = (ctx.regs[" << static_cast<int>(insn.dst_reg) << "] == 0);\n";
                    out << "        ctx.cf = (val == 0);\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::CmpRegImm32:
                out << "    {\n";
                out << "        const uint64_t lhs = " << (insn.is_64bit ? "ctx.regs[" : "static_cast<uint32_t>(ctx.regs[")
                    << static_cast<int>(insn.dst_reg) << (insn.is_64bit ? "]" : "])") << ";\n";
                out << "        const uint64_t rhs = " << (insn.is_64bit ? "static_cast<uint64_t>(" : "static_cast<uint32_t>(")
                    << insn.imm << "LL);\n";
                out << "        const uint64_t res = (lhs - rhs) & " << (insn.is_64bit ? "0xFFFFFFFFFFFFFFFFULL" : "0xFFFFFFFFULL") << ";\n";
                out << "        ctx.zf = (res == 0); ctx.cf = (lhs < rhs);\n";
                out << "        ctx.sf = (res & " << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL") << ") != 0;\n";
                out << "        ctx.of = (((lhs ^ rhs) & (lhs ^ res) & " << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL") << ") != 0);\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            case OpKind::CmpRegImm16:
                out << "    { const uint16_t lhs = static_cast<uint16_t>(ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n"
                    << "      const uint16_t rhs = static_cast<uint16_t>(" << insn.imm << "LL);\n"
                    << "      const uint16_t res = static_cast<uint16_t>(lhs - rhs);\n"
                    << "      ctx.zf = (res == 0); ctx.cf = (lhs < rhs);\n"
                    << "      ctx.sf = (res & 0x8000U) != 0;\n"
                    << "      ctx.of = (((lhs ^ rhs) & (lhs ^ res) & 0x8000U) != 0);\n"
                    << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            case OpKind::CmpRegReg:
                out << "    {\n";
                out << "        const uint64_t lhs = " << (insn.is_64bit ? "ctx.regs[" : "static_cast<uint32_t>(ctx.regs[")
                    << static_cast<int>(insn.dst_reg) << (insn.is_64bit ? "]" : "])") << ";\n";
                out << "        const uint64_t rhs = " << (insn.is_64bit ? "ctx.regs[" : "static_cast<uint32_t>(ctx.regs[")
                    << static_cast<int>(insn.src_reg) << (insn.is_64bit ? "]" : "])") << ";\n";
                out << "        ctx.zf = (lhs == rhs);\n";
                out << "        ctx.cf = (lhs < rhs);\n";
                out << "        const uint64_t res = lhs - rhs;\n";
                out << "        ctx.sf = (res & " << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL") << ") != 0;\n";
                out << "        ctx.of = (((lhs ^ rhs) & (lhs ^ res) & " << (insn.is_64bit ? "0x8000000000000000ULL" : "0x80000000ULL") << ") != 0);\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            case OpKind::TestRegReg:
                out << "    {\n";
                out << "        const " << (insn.is_64bit ? "uint64_t" : "uint32_t") << " res = ";
                if (!insn.is_64bit) out << "static_cast<uint32_t>(";
                out << "ctx.regs[" << static_cast<int>(insn.dst_reg) << "] & ctx.regs["
                    << static_cast<int>(insn.src_reg) << "]";
                if (!insn.is_64bit) out << ")";
                out << ";\n";
                out << "        ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (static_cast<" << (insn.is_64bit ? "int64_t" : "int32_t") << ">(res) < 0);\n";
                out << "        ctx.cf = false; ctx.of = false;\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0;\n";
                out << "    }\n";
                break;
            case OpKind::TestMemReg: {
                const std::string addr = insn.mem_index == 0xFF
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const std::string type = insn.is_64bit ? "uint64_t" : "uint32_t";
                out << "    { " << type << " lhs = 0; mem.read_bytes(" << addr
                    << ", &lhs, sizeof(lhs)); const " << type << " rhs = ";
                if (insn.is_64bit) out << "ctx.regs[" << static_cast<int>(insn.src_reg) << "]";
                else out << "static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "])";
                out << "; const " << type << " res = lhs & rhs;\n";
                out << "        ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (static_cast<" << (insn.is_64bit ? "int64_t" : "int32_t") << ">(res) < 0);\n";
                out << "        ctx.cf = false; ctx.of = false;\n";
                out << "        ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 0x0FU)) & 1U) != 0; }\n";
                break;
            }
            case OpKind::TestByteRegReg:
            case OpKind::TestByteMemReg: {
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                out << "    {\n        uint8_t lhs = 0;\n";
                if (insn.kind == OpKind::TestByteRegReg) {
                    out << "        lhs = static_cast<uint8_t>(";
                    if (insn.dst_byte_high) out << "ctx.regs[" << d << "] >> 8";
                    else out << "ctx.regs[" << d << "]";
                    out << ");\n";
                } else {
                    const std::string addr = insn.mem_index == 0xFF
                        ? hex64(insn.target_addr) + "ULL"
                        : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                    out << "        mem.read_bytes(" << addr << ", &lhs, 1);\n";
                }
                out << "        const uint8_t rhs = static_cast<uint8_t>(";
                if (insn.src_byte_high) out << "ctx.regs[" << s << "] >> 8";
                else out << "ctx.regs[" << s << "]";
                out << ");\n";
                out << "        const uint8_t res = lhs & rhs;\n";
                out << "        ctx.cf = false; ctx.of = false; ctx.zf = (res == 0);\n";
                out << "        ctx.sf = (res & 0x80) != 0;\n";
                out << "        ctx.pf = ((0x9669U >> (res & 0x0FU)) & 1U) != 0;\n    }\n";
                break;
            }
            case OpKind::JmpRel:
                if (local_labels.count(insn.target_addr)) out << "    goto " << label_for(insn.target_addr) << ";\n";
                else {
                    out << "    if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(" << hex64(insn.target_addr) << "ULL)) fn_ptr(ctx, mem);\n";
                    out << "    return;\n";
                }
                break;
            case OpKind::JeRel:
            case OpKind::JneRel:
            case OpKind::JlRel:
            case OpKind::JgeRel:
            case OpKind::JleRel:
            case OpKind::JgRel:
            case OpKind::JbRel:
            case OpKind::JaeRel:
            case OpKind::JbeRel:
            case OpKind::JaRel:
            case OpKind::JccRel:
            case OpKind::JrcxzRel:
            case OpKind::LoopRel:
            case OpKind::LoopeRel:
            case OpKind::LoopneRel: {
                const char* cond = "false";
                if (insn.kind == OpKind::LoopRel || insn.kind == OpKind::LoopeRel || insn.kind == OpKind::LoopneRel)
                    out << "    --ctx.regs[1];\n";
                switch (insn.kind) {
                    case OpKind::JeRel: cond = "ctx.zf"; break;
                    case OpKind::JneRel: cond = "!ctx.zf"; break;
                    case OpKind::JlRel: cond = "(ctx.sf != ctx.of)"; break;
                    case OpKind::JgeRel: cond = "(ctx.sf == ctx.of)"; break;
                    case OpKind::JleRel: cond = "(ctx.zf || (ctx.sf != ctx.of))"; break;
                    case OpKind::JgRel: cond = "(!ctx.zf && (ctx.sf == ctx.of))"; break;
                    case OpKind::JbRel: cond = "ctx.cf"; break;
                    case OpKind::JaeRel: cond = "!ctx.cf"; break;
                    case OpKind::JbeRel: cond = "(ctx.cf || ctx.zf)"; break;
                    case OpKind::JaRel: cond = "(!ctx.cf && !ctx.zf)"; break;
                    case OpKind::JccRel: cond = cond_expr(insn.imm); break;
                    case OpKind::JrcxzRel: cond = "(ctx.regs[1] == 0)"; break;
                    case OpKind::LoopRel: cond = "(ctx.regs[1] != 0)"; break;
                    case OpKind::LoopeRel: cond = "(ctx.regs[1] != 0 && ctx.zf)"; break;
                    case OpKind::LoopneRel: cond = "(ctx.regs[1] != 0 && !ctx.zf)"; break;
                    default: break;
                }
                if (local_labels.count(insn.target_addr)) {
                    out << "    if (" << cond << ") goto " << label_for(insn.target_addr) << ";\n";
                } else {
                    out << "    if (" << cond << ") {\n";
                    out << "        if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(" << hex64(insn.target_addr) << "ULL)) fn_ptr(ctx, mem);\n";
                    out << "        return;\n    }\n";
                }
                const uint64_t fallthrough = insn.address + insn.length;
                const auto next = next_instruction_addresses.find(insn.address);
                if (instruction_addresses.count(fallthrough) &&
                    next != next_instruction_addresses.end() && next->second != fallthrough) {
                    out << "    goto " << label_for(fallthrough) << ";\n";
                }
                break;
            }
            case OpKind::XchgRegReg: {
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                out << "    {\n";
                if (insn.is_64bit) {
                    out << "        const uint64_t tmp = ctx.regs[" << d << "];\n";
                    out << "        ctx.regs[" << d << "] = ctx.regs[" << s << "];\n";
                    out << "        ctx.regs[" << s << "] = tmp;\n";
                } else {
                    out << "        const uint32_t tmp = static_cast<uint32_t>(ctx.regs[" << d << "]);\n";
                    out << "        ctx.regs[" << d << "] = static_cast<uint32_t>(ctx.regs[" << s << "]);\n";
                    out << "        ctx.regs[" << s << "] = tmp;\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::XchgMemReg: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                out << "        mem.read_bytes(ctx.regs[" << d << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &raw, " << bytes << ");\n";
                out << "        const " << utype << " old_val = static_cast<" << utype << ">(raw);\n";
                out << "        const " << utype << " new_val = static_cast<" << utype << ">(ctx.regs[" << s << "]);\n";
                out << "        mem.write_bytes(ctx.regs[" << d << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &new_val, " << bytes << ");\n";
                out << "        ctx.regs[" << s << "] = old_val;\n";
                out << "    }\n";
                break;
            }
            case OpKind::CmpxchgRegReg:
            case OpKind::CmpxchgMemReg:
            case OpKind::CmpxchgRipReg: {
                const bool is_mem = insn.kind != OpKind::CmpxchgRegReg;
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* type = insn.is_64bit ? "uint64_t" : "uint32_t";
                const int d = int(insn.dst_reg), src = int(insn.src_reg);
                const std::string address = insn.kind == OpKind::CmpxchgRipReg
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { const " << type << " acc = static_cast<" << type << ">(ctx.rax());\n";
                if (is_mem) {
                    out << "      const " << type << " dst = static_cast<" << type << ">(mem.atomic_compare_exchange("
                        << address << ", acc, ctx.regs[" << src << "], " << bytes << "));\n";
                } else {
                    out << "      const " << type << " dst = static_cast<" << type << ">(ctx.regs[" << d << "]);\n";
                    out << "      if (acc == dst) ctx.regs[" << d << "] = static_cast<" << type << ">(ctx.regs[" << src << "]);\n";
                }
                out << "      const " << type << " res = acc - dst;\n";
                out << "      ctx.zf = acc == dst; ctx.cf = acc < dst; ctx.sf = (res >> " << (bytes * 8 - 1) << ") != 0;\n";
                out << "      ctx.of = (((acc ^ dst) & (acc ^ res)) >> " << (bytes * 8 - 1) << ") != 0;\n";
                out << "      ctx.pf = ((0x9669U >> (static_cast<uint8_t>(res) & 15)) & 1U) != 0;\n";
                out << "      if (!ctx.zf) ctx.rax() = dst; }\n";
                break;
            }
            case OpKind::Cmpxchg16bMem:
            case OpKind::Cmpxchg16bRipRel: {
                const std::string address = insn.kind == OpKind::Cmpxchg16bRipRel
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t expected_low = ctx.rax(); uint64_t expected_high = ctx.rdx();\n";
                out << "      ctx.zf = mem.atomic_compare_exchange128(" << address
                    << ", expected_low, expected_high, ctx.rbx(), ctx.rcx());\n";
                out << "      if (!ctx.zf) { ctx.rax() = expected_low; ctx.rdx() = expected_high; } }\n";
                break;
            }
            case OpKind::XaddRegReg:
            case OpKind::XaddMemReg: {
                const bool is_mem = (insn.kind == OpKind::XaddMemReg);
                const int bytes = insn.is_64bit ? 8 : 4;
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                out << "    {\n";
                if (is_mem) {
                    out << "        uint64_t raw = 0;\n";
                    out << "        mem.read_bytes(ctx.regs[" << d << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &raw, " << bytes << ");\n";
                    out << "        const " << utype << " old_val = static_cast<" << utype << ">(raw);\n";
                } else {
                    out << "        const " << utype << " old_val = static_cast<" << utype << ">(ctx.regs[" << d << "]);\n";
                }
                out << "        const " << utype << " add_val = static_cast<" << utype << ">(ctx.regs[" << s << "]);\n";
                out << "        const " << utype << " sum = old_val + add_val;\n";
                if (is_mem) {
                    out << "        mem.write_bytes(ctx.regs[" << d << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &sum, " << bytes << ");\n";
                } else {
                    out << "        ctx.regs[" << d << "] = sum;\n";
                }
                out << "        ctx.regs[" << s << "] = old_val;\n";
                out << "        ctx.zf = (sum == 0);\n";
                out << "        ctx.sf = (static_cast<" << stype << ">(sum) < 0);\n";
                out << "    }\n";
                break;
            }
            case OpKind::CmovccRegReg:
                out << "    if (" << cond_expr(insn.imm) << ") ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = "
                    << (insn.is_64bit ? "" : "static_cast<uint32_t>(")
                    << "ctx.regs[" << static_cast<int>(insn.src_reg) << "]"
                    << (insn.is_64bit ? "" : ")") << ";\n";
                break;
            case OpKind::CmovccRegMem:
            case OpKind::CmovccRegRipMem: {
                const unsigned width = insn.scale ? insn.scale : (insn.is_64bit ? 8U : 4U);
                const char* value_type = width == 2 ? "uint16_t" : (width == 8 ? "uint64_t" : "uint32_t");
                out << "    { " << value_type << " source = 0;\n";
                if (insn.kind == OpKind::CmovccRegRipMem) {
                    out << "      mem.read_bytes(" << hex64(insn.target_addr) << "ULL, &source, " << width << ");\n";
                } else {
                    out << "      mem.read_bytes(" << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                        << ", &source, " << width << ");\n";
                }
                out << "      if (" << cond_expr(insn.imm) << ") ";
                if (width == 2) {
                    out << "ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = (ctx.regs["
                        << static_cast<int>(insn.dst_reg) << "] & ~0xFFFFULL) | source;\n";
                } else {
                    out << "ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = "
                        << (width == 8 ? "source" : "static_cast<uint32_t>(source)") << ";\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::SetccReg:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = (ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "] & ~0xFFULL) | (" << cond_expr(insn.imm) << " ? 1ULL : 0ULL);\n";
                break;
            case OpKind::SetccMem:
            case OpKind::SetccRipMem: {
                out << "    { const uint8_t value = " << cond_expr(insn.imm) << " ? 1 : 0; mem.write_bytes(";
                if (insn.kind == OpKind::SetccRipMem) {
                    out << hex64(insn.target_addr) << "ULL";
                } else {
                    out << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                }
                out << ", &value, 1); }\n";
                break;
            }
            case OpKind::CallRel32:
            case OpKind::CallRipRelMem: {
                bool moved_early = false;
                for (const auto& move : early_call_moves) {
                    if (move.original_call_site == insn.address) {
                        moved_early = true;
                        out << "    // call moved earlier to break the validated startup re-entry\n";
                        break;
                    }
                }
                if (moved_early) break;
                auto it = call_targets.find(insn.target_addr);
                if (it != call_targets.end()) {
                    for (const auto& publication : early_global_publications) {
                        if (publication.call_site == insn.address &&
                            publication.target_address == insn.target_addr &&
                            publication.source_register < 16) {
                            out << "    mem.write64(" << hex64(publication.global_address)
                                << "ULL, ctx.regs[" << static_cast<unsigned>(publication.source_register)
                                << "]); // publish object before re-entrant constructor\n";
                        }
                    }
                    for (const auto& move : early_call_moves) {
                        if (move.before_call_site != insn.address) continue;
                        const auto moved_target = call_targets.find(move.target_address);
                        if (moved_target == call_targets.end())
                            throw std::runtime_error("Early moved call target was not emitted");
                        out << "    { const auto saved_context = ctx;\n"
                            << "      mem.push64(ctx, " << hex64(insn.address + insn.length) << "ULL);\n"
                            << "      " << moved_target->second << "(ctx, mem);\n"
                            << "      ctx = saved_context; }\n";
                    }
                    out << "    { const uint64_t saved[] = {ctx.regs[3], ctx.regs[4], ctx.regs[5], ctx.regs[12], ctx.regs[13], ctx.regs[14], ctx.regs[15]};\n";
                    out << "    mem.push64(ctx, " << hex64(insn.address + insn.length) << "ULL);\n";
                    out << "    " << it->second << "(ctx, mem);\n";
                    out << "    const int registers[] = {3, 4, 5, 12, 13, 14, 15};\n";
                    out << "    for (int i = 0; i < 7; ++i) ctx.regs[registers[i]] = saved[i]; }\n";
                } else {
                    out << "    throw std::runtime_error(\"Unresolved call " << hex64(insn.target_addr) << "\");\n";
                }
                {
                    const uint64_t fallthrough = insn.address + insn.length;
                    const auto next = next_instruction_addresses.find(insn.address);
                    if (instruction_addresses.count(fallthrough) &&
                        next != next_instruction_addresses.end() && next->second != fallthrough) {
                        out << "    goto " << label_for(fallthrough) << ";\n";
                    }
                }
                break;
            }
            case OpKind::JmpRipRelMem: {
                auto it = call_targets.find(insn.target_addr);
                if (it != call_targets.end()) {
                    out << "    " << it->second << "(ctx, mem);\n";
                } else {
                    out << "    if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(mem.read64("
                        << hex64(insn.target_addr) << "ULL))) {\n";
                    out << "        fn_ptr(ctx, mem);\n";
                    out << "    } else {\n";
                    out << "        ps4::runtime::RuntimeLogger::instance().log_unresolved_target(\"JmpRipRelMem\", mem.read64(" << hex64(insn.target_addr) << "ULL), " << hex64(insn.address) << "ULL);\n";
                    out << "        throw std::runtime_error(\"Unresolved JmpRipRelMem at " << hex64(insn.address) << "\");\n";
                    out << "    }\n";
                }
                out << "    return;\n";
                break;
            }
            case OpKind::JmpReg:
                if (insn.address == 0x37992ULL) {
                    out << "    ps4::runtime::RuntimeLogger::instance().log_vtable_slots(mem, mem.read64(ctx.regs[7]), 192, ctx.regs["
                        << static_cast<int>(insn.dst_reg) << "]);\n";
                }
                if (auto jt_it = jt_by_addr.find(insn.address); jt_it != jt_by_addr.end() && !jt_it->second->targets.empty()) {
                    out << "    switch (ctx.regs[" << static_cast<int>(insn.dst_reg) << "]) {\n";
                    for (uint64_t t : jt_it->second->targets) {
                        out << "        case " << hex64(t) << "ULL: goto " << label_for(t) << ";\n";
                    }
                    out << "        default:\n";
                    out << "            if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(ctx.regs["
                        << static_cast<int>(insn.dst_reg) << "])) fn_ptr(ctx, mem);\n";
                    out << "            else { ps4::runtime::RuntimeLogger::instance().log_unresolved_target(\"JmpReg\", ctx.regs[" << static_cast<int>(insn.dst_reg) << "], " << hex64(insn.address) << "ULL);\n";
                    out << "                throw std::runtime_error(\"Unresolved JmpReg at " << hex64(insn.address) << "\"); }\n";
                    out << "            return;\n";
                    out << "    }\n";
                } else {
                    out << "    // salto indireto via reg[" << static_cast<int>(insn.dst_reg) << "]\n";
                    out << "    if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(ctx.regs["
                        << static_cast<int>(insn.dst_reg) << "])) fn_ptr(ctx, mem);\n";
                    out << "    else { ps4::runtime::RuntimeLogger::instance().log_unresolved_target(\"JmpReg\", ctx.regs[" << static_cast<int>(insn.dst_reg) << "], " << hex64(insn.address) << "ULL);\n";
                    out << "        throw std::runtime_error(\"Unresolved JmpReg at " << hex64(insn.address) << "\"); }\n";
                    out << "    return;\n";
                }
                break;
            case OpKind::CallReg:
                out << "    if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "])) {\n";
                out << "        const uint64_t saved[] = {ctx.regs[3], ctx.regs[4], ctx.regs[5], ctx.regs[12], ctx.regs[13], ctx.regs[14], ctx.regs[15]};\n";
                out << "        mem.push64(ctx, " << hex64(insn.address + insn.length) << "ULL);\n";
                out << "        fn_ptr(ctx, mem);\n";
                out << "        const int registers[] = {3, 4, 5, 12, 13, 14, 15};\n";
                out << "        for (int i = 0; i < 7; ++i) ctx.regs[registers[i]] = saved[i];\n";
                out << "    } else {\n";
                out << "        ps4::runtime::RuntimeLogger::instance().log_unresolved_target(\"CallReg\", ctx.regs[" << static_cast<int>(insn.dst_reg) << "], " << hex64(insn.address) << "ULL);\n";
                out << "        throw std::runtime_error(\"Unresolved CallReg at " << hex64(insn.address) << "\");\n";
                out << "    }\n";
                break;
            case OpKind::CallMemDisp:
            case OpKind::JmpMemDisp: {
                const bool is_jmp = (insn.kind == OpKind::JmpMemDisp);
                out << "    { const uint64_t indirect_target = mem.read64("
                    << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.mem_disp) << ");\n";
                out << "      if (auto fn_ptr = ps4::runtime::SyncManager::instance().find_function(indirect_target)) {\n";
                if (!is_jmp) {
                    out << "        const uint64_t saved[] = {ctx.regs[3], ctx.regs[4], ctx.regs[5], ctx.regs[12], ctx.regs[13], ctx.regs[14], ctx.regs[15]};\n";
                    out << "        mem.push64(ctx, " << hex64(insn.address + insn.length) << "ULL);\n";
                }
                out << "        fn_ptr(ctx, mem);\n";
                if (!is_jmp) {
                    out << "        const int registers[] = {3, 4, 5, 12, 13, 14, 15};\n";
                    out << "        for (int i = 0; i < 7; ++i) ctx.regs[registers[i]] = saved[i];\n";
                }
                out << "      } else {\n";
                out << "        ps4::runtime::RuntimeLogger::instance().log_unresolved_target(\"Vtable\", indirect_target, "
                    << hex64(insn.address) << "ULL, ctx.regs[7], ctx.regs[" << static_cast<int>(insn.dst_reg) << "]);\n";
                out << "        ps4::runtime::RuntimeLogger::instance().log_vtable_slots(mem, ctx.regs["
                    << static_cast<int>(insn.dst_reg) << "], " << insn.mem_disp << "LL, indirect_target);\n";
                if (is_jmp) {
                    out << "        throw std::runtime_error(\"Unresolved JmpMemDisp at " << hex64(insn.address) << "\");\n";
                } else {
                    out << "        throw std::runtime_error(\"Unresolved CallMemDisp at " << hex64(insn.address) << "\");\n";
                }
                out << "      }\n";
                out << "    }\n";
                if (is_jmp) out << "    return;\n";
                break;
            }
            case OpKind::MovapsRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm[" << static_cast<int>(insn.src_reg) << "];\n";
                break;
            case OpKind::XorpsRegReg:
            case OpKind::PxorRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[0] ^= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u64[0];\n";
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] ^= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u64[1];\n";
                break;
            case OpKind::MovssRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] = ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0];\n";
                break;
            case OpKind::AddssRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] += ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0];\n";
                break;
            case OpKind::SubssRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] -= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0];\n";
                break;
            case OpKind::MulssRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] *= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0];\n";
                break;
            case OpKind::DivssRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] /= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0];\n";
                break;
            case OpKind::MovsdRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] = ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0];\n";
                break;
            case OpKind::AddsdRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] += ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0];\n";
                break;
            case OpKind::SubsdRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] -= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0];\n";
                break;
            case OpKind::MulsdRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] *= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0];\n";
                break;
            case OpKind::DivsdRegReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] /= ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0];\n";
                break;
            case OpKind::VexMovqXmmReg:
                out << "    ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "] = {};\n";
                [[fallthrough]];
            case OpKind::MovqXmmReg:
                if (insn.is_64bit) {
                    out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[0] = ctx.regs[" << static_cast<int>(insn.src_reg) << "];\n";
                    out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] = 0;\n";
                } else {
                    out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[0] = static_cast<uint32_t>(ctx.regs[" << static_cast<int>(insn.src_reg) << "]);\n";
                    out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] = 0;\n";
                }
                break;
            case OpKind::VexMovqRegXmm:
            case OpKind::MovqRegXmm:
                if (insn.is_64bit) {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u64[0];\n";
                } else {
                    out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u32[0];\n";
                }
                break;
            case OpKind::Cvtsi2ssXmmReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] = static_cast<float>(static_cast<"
                    << (insn.is_64bit ? "int64_t" : "int32_t") << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]));\n";
                break;
            case OpKind::Cvtsi2sdXmmReg:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] = static_cast<double>(static_cast<"
                    << (insn.is_64bit ? "int64_t" : "int32_t") << ">(ctx.regs[" << static_cast<int>(insn.src_reg) << "]));\n";
                break;
            case OpKind::Cvttss2siRegXmm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = "
                    << (insn.is_64bit ? "static_cast<uint64_t>(static_cast<int64_t>(" : "static_cast<uint32_t>(static_cast<int32_t>(")
                    << "ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[0]));\n";
                break;
            case OpKind::Cvttsd2siRegXmm:
                out << "    ctx.regs[" << static_cast<int>(insn.dst_reg) << "] = "
                    << (insn.is_64bit ? "static_cast<uint64_t>(static_cast<int64_t>(" : "static_cast<uint32_t>(static_cast<int32_t>(")
                    << "ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[0]));\n";
                break;
            case OpKind::UcomissXmmXmm:
            case OpKind::UcomisdXmmXmm: {
                const bool is_dbl = (insn.kind == OpKind::UcomisdXmmXmm);
                const char* ftype = is_dbl ? "double" : "float";
                const char* field = is_dbl ? ".f64[0]" : ".f32[0]";
                out << "    {\n";
                out << "        const " << ftype << " a = ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << ";\n";
                out << "        const " << ftype << " b = ctx.xmm[" << static_cast<int>(insn.src_reg) << "]" << field << ";\n";
                out << "        if (std::isnan(a) || std::isnan(b)) { ctx.zf = true; ctx.cf = true; }\n";
                out << "        else { ctx.zf = (a == b); ctx.cf = (a < b); }\n";
                out << "        ctx.sf = false;\n";
                out << "    }\n";
                break;
            }
            case OpKind::Cvtss2sdXmmXmm:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] = static_cast<double>(ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].f32[0]);\n";
                break;
            case OpKind::Cvtsd2ssXmmXmm:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] = static_cast<float>(ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].f64[0]);\n";
                break;
            case OpKind::SqrtssXmmXmm:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f32[0] = std::sqrt(ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].f32[0]);\n";
                break;
            case OpKind::SqrtsdXmmXmm:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].f64[0] = std::sqrt(ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "].f64[0]);\n";
                break;
            case OpKind::MovssXmmMem:
            case OpKind::MovsdXmmMem: {
                const int bytes = (insn.kind == OpKind::MovsdXmmMem) ? 8 : 4;
                const char* field = (insn.kind == OpKind::MovsdXmmMem) ? ".u64[0]" : ".u32[0]";
                out << "    mem.read_bytes(" << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.imm)
                    << ", &ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << ", " << bytes << ");\n";
                break;
            }
            case OpKind::MovssMemXmm:
            case OpKind::MovsdMemXmm: {
                const int bytes = (insn.kind == OpKind::MovsdMemXmm) ? 8 : 4;
                const char* field = (insn.kind == OpKind::MovsdMemXmm) ? ".u64[0]" : ".u32[0]";
                out << "    mem.write_bytes(" << mem_addr_expr(insn.dst_reg, insn.mem_index, insn.mem_scale, insn.imm)
                    << ", &ctx.xmm[" << static_cast<int>(insn.src_reg) << "]" << field << ", " << bytes << ");\n";
                break;
            }
            case OpKind::ScalarFloatMem: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                const char* op_str = (insn.scale == 0x58) ? "+="
                    : ((insn.scale == 0x59) ? "*="
                    : ((insn.scale == 0x5C) ? "-=" : "/="));
                out << "    {\n";
                out << "        " << ftype << " rhs = 0;\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &rhs, " << bytes << ");\n";
                out << "        ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << " " << op_str << " rhs;\n";
                out << "    }\n";
                break;
            }
            case OpKind::UcomiRipRel: {
                const char* type = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                out << "    {\n        " << type << " rhs{};\n";
                out << "        mem.read_bytes(" << hex64(insn.target_addr) << "ULL, &rhs, "
                    << (insn.is_64bit ? 8 : 4) << ");\n";
                out << "        const " << type << " lhs = ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << ";\n";
                out << "        const bool unordered = std::isnan(lhs) || std::isnan(rhs);\n";
                out << "        ctx.zf = unordered || lhs == rhs; ctx.cf = unordered || lhs < rhs;\n";
                out << "        ctx.pf = unordered; ctx.sf = false; ctx.of = false;\n    }\n";
                break;
            }
            case OpKind::UcomiMem: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                out << "    {\n";
                out << "        " << ftype << " rhs = 0;\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &rhs, " << bytes << ");\n";
                out << "        const " << ftype << " lhs = ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << ";\n";
                out << "        ctx.zf = (lhs == rhs);\n";
                out << "        ctx.cf = (lhs < rhs);\n";
                out << "        ctx.sf = false;\n";
                out << "    }\n";
                break;
            }
            case OpKind::Cvtsi2fpMem: {
                const int ibytes = (insn.scale == 8) ? 8 : 4;
                const char* itype = (insn.scale == 8) ? "int64_t" : "int32_t";
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                out << "    {\n";
                out << "        uint64_t raw = 0;\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &raw, " << ibytes << ");\n";
                out << "        ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field
                    << " = static_cast<" << ftype << ">(static_cast<" << itype << ">(raw));\n";
                out << "    }\n";
                break;
            }
            case OpKind::SqrtScalarMem: {
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                out << "    {\n";
                out << "        " << ftype << " rhs = 0;\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &rhs, " << bytes << ");\n";
                out << "        ctx.xmm[" << static_cast<int>(insn.dst_reg) << "]" << field << " = std::sqrt(rhs);\n";
                out << "    }\n";
                break;
            }
            case OpKind::Vec128FloatMem: {
                const int d = static_cast<int>(insn.dst_reg);
                const int lanes = insn.is_64bit ? 2 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[i]" : ".f32[i]";
                out << "    {\n";
                out << "        " << ftype << " rhs[" << lanes << "]{};\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), rhs, 16);\n";
                if (insn.scale == 0x5D || insn.scale == 0x5F) {
                    const char* fn = (insn.scale == 0x5D) ? "std::min" : "std::max";
                    out << "        for (int i = 0; i < " << lanes << "; ++i) ctx.xmm[" << d << "]" << field << " = " << fn
                        << "(ctx.xmm[" << d << "]" << field << ", rhs[i]);\n";
                } else {
                    const char* op_str = (insn.scale == 0x58) ? "+="
                        : ((insn.scale == 0x5C) ? "-="
                        : ((insn.scale == 0x59) ? "*=" : "/="));
                    out << "        for (int i = 0; i < " << lanes << "; ++i) ctx.xmm[" << d << "]" << field << " " << op_str << " rhs[i];\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::Vec128DoubleReg: {
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                if (insn.scale == 0x5D || insn.scale == 0x5F) {
                    const char* fn = (insn.scale == 0x5D) ? "std::min" : "std::max";
                    out << "    for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].f64[i] = " << fn
                        << "(ctx.xmm[" << d << "].f64[i], ctx.xmm[" << s << "].f64[i]);\n";
                } else {
                    const char* op_str = (insn.scale == 0x58) ? "+="
                        : ((insn.scale == 0x5C) ? "-="
                        : ((insn.scale == 0x59) ? "*=" : "/="));
                    out << "    for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].f64[i] " << op_str
                        << " ctx.xmm[" << s << "].f64[i];\n";
                }
                break;
            }
            case OpKind::Vec128IntReg:
            case OpKind::Vec128IntMem: {
                const bool is_mem = (insn.kind == OpKind::Vec128IntMem);
                const int d = static_cast<int>(insn.dst_reg);
                const bool is_32 = (insn.scale == 0xFE || insn.scale == 0xFA);
                const int lanes = is_32 ? 4 : 2;
                const char* utype = is_32 ? "uint32_t" : "uint64_t";
                const char* field = is_32 ? ".u32[i]" : ".u64[i]";
                const char* op_str = (insn.scale == 0xDB) ? "&="
                    : ((insn.scale == 0xEB) ? "|="
                    : ((insn.scale == 0xFA || insn.scale == 0xFB) ? "-=" : "+="));
                if (is_mem) {
                    out << "    {\n";
                    out << "        " << utype << " rhs[" << lanes << "]{};\n";
                    out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                        << "] + static_cast<int64_t>(" << insn.imm << "LL), rhs, 16);\n";
                    out << "        for (int i = 0; i < " << lanes << "; ++i) ctx.xmm[" << d << "]" << field << " " << op_str << " rhs[i];\n";
                    out << "    }\n";
                } else {
                    out << "    for (int i = 0; i < " << lanes << "; ++i) ctx.xmm[" << d << "]" << field << " " << op_str
                        << " ctx.xmm[" << static_cast<int>(insn.src_reg) << "]" << field << ";\n";
                }
                break;
            }
            case OpKind::Vec128ShiftImm: {
                const int d = static_cast<int>(insn.dst_reg);
                const int lanes = insn.is_64bit ? 2 : 4;
                const int bits  = insn.is_64bit ? 64 : 32;
                const char* utype = insn.is_64bit ? "uint64_t" : "uint32_t";
                const char* stype = insn.is_64bit ? "int64_t"  : "int32_t";
                const char* field = insn.is_64bit ? ".u64[i]" : ".u32[i]";
                const int sh = static_cast<int>(insn.imm);
                out << "    for (int i = 0; i < " << lanes << "; ++i) {\n";
                if (sh >= bits) {
                    if (insn.scale == 1) {
                        out << "        ctx.xmm[" << d << "]" << field << " = (static_cast<" << stype << ">(ctx.xmm[" << d
                            << "]" << field << ") < 0) ? static_cast<" << utype << ">(~0ULL) : 0;\n";
                    } else {
                        out << "        ctx.xmm[" << d << "]" << field << " = 0;\n";
                    }
                } else if (insn.scale == 2) {
                    out << "        ctx.xmm[" << d << "]" << field << " <<= " << sh << ";\n";
                } else if (insn.scale == 0) {
                    out << "        ctx.xmm[" << d << "]" << field << " >>= " << sh << ";\n";
                } else {
                    out << "        ctx.xmm[" << d << "]" << field << " = static_cast<" << utype << ">(static_cast<" << stype
                        << ">(ctx.xmm[" << d << "]" << field << ") >> " << sh << ");\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::Vec128CmpReg: {
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                const char* cmp_op = (insn.scale == 0x76) ? "==" : ">";
                out << "    for (int i = 0; i < 4; ++i) ctx.xmm[" << d << "].u32[i] = (static_cast<int32_t>(ctx.xmm["
                    << d << "].u32[i]) " << cmp_op << " static_cast<int32_t>(ctx.xmm[" << s
                    << "].u32[i])) ? 0xFFFFFFFFu : 0u;\n";
                break;
            }
            case OpKind::VexZeroUpper:
                out << "    // vzeroupper\n";
                break;
            case OpKind::VexBitwise3OpMem: {
                const int d = insn.dst_reg, a = insn.index_reg;
                const char* op = insn.scale == 0x54 ? "&" : insn.scale == 0x56 ? "|" : "^";
                const auto addr = mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { const auto a = ctx.xmm[" << a << "];";
                if (insn.is_64bit) out << " const auto ah = ctx.ymm_hi[" << a << "];";
                out << " uint64_t b[2]; mem.read_bytes(" << addr << ", b, 16);\n";
                out << "      for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].u64[i] = a.u64[i] " << op << " b[i];\n";
                if (insn.is_64bit) {
                    out << "      mem.read_bytes((" << addr << ") + 16, b, 16);\n";
                    out << "      for (int i = 0; i < 2; ++i) ctx.ymm_hi[" << d << "].u64[i] = ah.u64[i] " << op << " b[i];\n";
                } else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexBitwise3Op: {
                const int d = static_cast<int>(insn.dst_reg);
                const int v = static_cast<int>(insn.index_reg);
                const int s = static_cast<int>(insn.src_reg);
                const char* op_str = (insn.scale == 0x54) ? "&" : ((insn.scale == 0x56) ? "|" : "^");
                out << "    for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].u64[i] = ctx.xmm[" << v
                    << "].u64[i] " << op_str << " ctx.xmm[" << s << "].u64[i];\n";
                break;
            }
            case OpKind::VexBitwise3OpRipRel: {
                const int d = static_cast<int>(insn.dst_reg);
                const int a = static_cast<int>(insn.index_reg);
                const char* op = insn.scale == 0x54 ? "&" : insn.scale == 0x56 ? "|" : "^";
                out << "    { const auto a = ctx.xmm[" << a << "];";
                if (insn.is_64bit) out << " const auto ah = ctx.ymm_hi[" << a << "];";
                out << " uint64_t b[2]; mem.read_bytes(" << hex64(insn.target_addr) << "ULL, b, 16);\n";
                out << "      for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].u64[i] = a.u64[i] " << op << " b[i];\n";
                if (insn.is_64bit) {
                    out << "      mem.read_bytes(" << hex64(insn.target_addr + 16) << "ULL, b, 16);\n";
                    out << "      for (int i = 0; i < 2; ++i) ctx.ymm_hi[" << d << "].u64[i] = ah.u64[i] " << op << " b[i];\n";
                } else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexPackedFloat3Op:
            case OpKind::VexPackedFloatRipRel: {
                const bool rip = insn.kind == OpKind::VexPackedFloatRipRel;
                const char* op = insn.scale == 0x58 ? "+" : insn.scale == 0x59 ? "*" : insn.scale == 0x5C ? "-" : "/";
                if (insn.is_64bit) {
                    out << "    { for (int i = 0; i < 2; ++i) ctx.xmm[" << static_cast<int>(insn.dst_reg)
                        << "].f64[i] = ctx.xmm[" << static_cast<int>(insn.index_reg) << "].f64[i] " << op << " ";
                    if (rip) out << "mem.read64(" << hex64(insn.target_addr) << "ULL + i * 8)";
                    else out << "ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f64[i]";
                    out << "; }\n";
                    break;
                }
                out << "    {\n";
                if (rip) out << "        float rhs[4]{}; mem.read_bytes(" << hex64(insn.target_addr) << "ULL, rhs, 16);\n";
                out << "        for (int i = 0; i < 4; ++i) ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].f32[i] = ctx.xmm[" << static_cast<int>(insn.index_reg) << "].f32[i] " << op << " ";
                if (rip) out << "rhs[i]";
                else out << "ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[i]";
                out << ";\n    }\n";
                break;
            }
            case OpKind::VexScalarFloat3Op:
            case OpKind::VexScalarFloat3OpMem: {
                const bool is_mem = (insn.kind == OpKind::VexScalarFloat3OpMem);
                const int d = static_cast<int>(insn.dst_reg);
                const int v = static_cast<int>(insn.index_reg);
                const int s = static_cast<int>(insn.src_reg);
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                const bool is_minmax = (insn.scale == 0x5D || insn.scale == 0x5F);
                const bool is_min = (insn.scale == 0x5D);
                const char* op_str = (insn.scale == 0x58) ? "+"
                    : ((insn.scale == 0x5C) ? "-"
                    : ((insn.scale == 0x59) ? "*" : "/"));
                if (is_mem) {
                    out << "    {\n";
                    out << "        " << ftype << " rhs = 0;\n";
                    out << "        mem.read_bytes(ctx.regs[" << s << "] + static_cast<int64_t>(" << insn.mem_disp << "LL), &rhs, " << bytes << ");\n";
                    out << "        const " << ftype << " lhs = ctx.xmm[" << v << "]" << field << ";\n";
                    out << "        ctx.xmm[" << d << "] = ctx.xmm[" << v << "];\n";
                    if (is_minmax) {
                        out << "        ctx.xmm[" << d << "]" << field << " = (std::isnan(lhs) || std::isnan(rhs) || lhs == rhs) ? rhs : (lhs "
                            << (is_min ? "<" : ">") << " rhs ? lhs : rhs);\n";
                    } else {
                        out << "        ctx.xmm[" << d << "]" << field << " = lhs " << op_str << " rhs;\n";
                    }
                    out << "        ctx.ymm_hi[" << d << "] = {};\n";
                    out << "    }\n";
                } else {
                    out << "    { const " << ftype << " lhs = ctx.xmm[" << v << "]" << field << ";\n"
                        << "      const " << ftype << " rhs = ctx.xmm[" << s << "]" << field << ";\n"
                        << "      ctx.xmm[" << d << "] = ctx.xmm[" << v << "];\n";
                    if (is_minmax) {
                        out << "      ctx.xmm[" << d << "]" << field << " = (std::isnan(lhs) || std::isnan(rhs) || lhs == rhs) ? rhs : (lhs "
                            << (is_min ? "<" : ">") << " rhs ? lhs : rhs);\n";
                    } else {
                        out << "      ctx.xmm[" << d << "]" << field << " = lhs " << op_str << " rhs;\n";
                    }
                    out << "      ctx.ymm_hi[" << d << "] = {}; }\n";
                }
                break;
            }
            case OpKind::VexRoundScalarSsReg:
            case OpKind::VexRoundScalarSsMem:
            case OpKind::VexRoundScalarSdReg:
            case OpKind::VexRoundScalarSdMem: {
                const int d = static_cast<int>(insn.dst_reg);
                const int a = static_cast<int>(insn.index_reg);
                const bool is_sd = insn.kind == OpKind::VexRoundScalarSdReg ||
                                   insn.kind == OpKind::VexRoundScalarSdMem;
                const char* scalar_type = is_sd ? "double" : "float";
                const char* scalar_field = is_sd ? ".f64[0]" : ".f32[0]";
                const int scalar_size = is_sd ? 8 : 4;
                out << "    { const auto src1 = ctx.xmm[" << a << "]; " << scalar_type << " src2 = 0.0;\n";
                const bool is_reg = insn.kind == OpKind::VexRoundScalarSsReg ||
                                    insn.kind == OpKind::VexRoundScalarSdReg;
                if (is_reg) {
                    out << "      src2 = ctx.xmm[" << static_cast<int>(insn.src_reg) << "]" << scalar_field << ";\n";
                } else if (insn.src_reg == 0xFF) {
                    out << "      mem.read_bytes(" << hex64(insn.target_addr) << "ULL, &src2, " << scalar_size << ");\n";
                } else {
                    out << "      mem.read_bytes(" << mem_addr_expr(insn.src_reg, insn.mem_index,
                                                                  insn.mem_scale, insn.mem_disp)
                        << ", &src2, " << scalar_size << ");\n";
                }
                out << "      const unsigned mode = (" << (insn.imm & 4) << "u != 0) ? ((ctx.mxcsr >> 13) & 3u) : "
                    << (insn.imm & 3) << "u;\n"
                    << "      " << scalar_type << " rounded = 0.0; switch (mode) {\n"
                    << "        case 0: rounded = std::nearbyint(src2); break;\n"
                    << "        case 1: rounded = std::floor(src2); break;\n"
                    << "        case 2: rounded = std::ceil(src2); break;\n"
                    << "        default: rounded = std::trunc(src2); break;\n"
                    << "      }\n"
                    << "      ctx.xmm[" << d << "] = src1; ctx.xmm[" << d << "]" << scalar_field << " = rounded;\n"
                    << "      ctx.ymm_hi[" << d << "] = {}; }\n";
                break;
            }
            case OpKind::VexMovddupRipRel:
                out << "    { uint64_t value = 0; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &value, 8); ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u64[0] = value; ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] = value; }\n";
                break;
            case OpKind::VexSqrtpsReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                out << "    { const auto low = ctx.xmm[" << s << "];";
                if (insn.is_64bit) out << " const auto high = ctx.ymm_hi[" << s << "];";
                out << " for (int i = 0; i < 4; ++i) ctx.xmm[" << d << "].f32[i] = std::sqrt(low.f32[i]);\n";
                if (insn.is_64bit)
                    out << "      for (int i = 0; i < 4; ++i) ctx.ymm_hi[" << d << "].f32[i] = std::sqrt(high.f32[i]);\n";
                else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexMovlhpsReg:
                out << "    { const uint64_t lo = ctx.xmm[" << static_cast<int>(insn.index_reg)
                    << "].u64[0], hi = ctx.xmm[" << static_cast<int>(insn.src_reg)
                    << "].u64[0]; ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u64[0] = lo; ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u64[1] = hi; ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "] = {}; }\n";
                break;
            case OpKind::VexUnpcklpsReg: {
                const int d = insn.dst_reg, a = insn.index_reg, b = insn.src_reg;
                out << "    { const auto a = ctx.xmm[" << a << "], b = ctx.xmm[" << b << "];\n";
                out << "      ctx.xmm[" << d << "].u32[0] = a.u32[0]; ctx.xmm[" << d
                    << "].u32[1] = b.u32[0]; ctx.xmm[" << d << "].u32[2] = a.u32[1]; ctx.xmm["
                    << d << "].u32[3] = b.u32[1];\n";
                if (insn.is_64bit) {
                    out << "      const auto ah = ctx.ymm_hi[" << a << "], bh = ctx.ymm_hi[" << b << "];\n";
                    out << "      ctx.ymm_hi[" << d << "].u32[0] = ah.u32[0]; ctx.ymm_hi[" << d
                        << "].u32[1] = bh.u32[0]; ctx.ymm_hi[" << d << "].u32[2] = ah.u32[1]; ctx.ymm_hi["
                        << d << "].u32[3] = bh.u32[1];\n";
                } else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexUnpcklpdRipRel:
                out << "    { uint64_t value = 0; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &value, 8); ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u64[0] = ctx.xmm[" << static_cast<int>(insn.index_reg)
                    << "].u64[0]; ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] = value; }\n";
                break;
            case OpKind::VexRipRelStore:
                out << "    mem.write_bytes(" << hex64(insn.target_addr)
                    << "ULL, &ctx.xmm[" << static_cast<int>(insn.src_reg) << "], "
                    << static_cast<int>(insn.scale) << ");\n";
                break;
            case OpKind::VexBroadcastSsReg: {
                const int d = insn.dst_reg, s = insn.src_reg;
                out << "    { const uint32_t value = ctx.xmm[" << s << "].u32[0];\n";
                out << "      for (auto& lane : ctx.xmm[" << d << "].u32) lane = value;\n";
                if (insn.is_64bit)
                    out << "      for (auto& lane : ctx.ymm_hi[" << d << "].u32) lane = value;\n";
                else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexBroadcastSsRipRel:
                out << "    { uint32_t value = 0; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &value, 4); for (auto& lane : ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u32) lane = value; ";
                if (insn.is_64bit)
                    out << "for (auto& lane : ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "].u32) lane = value; }\n";
                else out << "ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "] = {}; }\n";
                break;
            case OpKind::VexBroadcastF128RipRel:
                out << "    { ps4::runtime::XmmReg value{}; mem.read_bytes(" << hex64(insn.target_addr)
                    << "ULL, &value, 16); ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "] = value; ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "] = value; }\n";
                break;
            case OpKind::VexBroadcastSdRipRel:
                out << "    { const uint64_t value = mem.read64(" << hex64(insn.target_addr)
                    << "ULL); for (auto& lane : ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].u64) lane = value; for (auto& lane : ctx.ymm_hi["
                    << static_cast<int>(insn.dst_reg) << "].u64) lane = value; }\n";
                break;
            case OpKind::VexRipRelLoad:
                out << "    mem.read_bytes(0x" << std::hex << insn.target_addr << std::dec
                    << "ULL, &ctx.xmm[" << static_cast<int>(insn.dst_reg) << "], "
                    << static_cast<int>(insn.scale) << ");\n";
                break;
            case OpKind::VexRipRelFloatOp: {
                const int d = static_cast<int>(insn.dst_reg);
                const int v = static_cast<int>(insn.index_reg);
                const int bytes = insn.is_64bit ? 8 : 4;
                const char* ftype = insn.is_64bit ? "double" : "float";
                const char* field = insn.is_64bit ? ".f64[0]" : ".f32[0]";
                const char* op_str = (insn.scale == 0x58) ? "+"
                    : ((insn.scale == 0x5C) ? "-"
                    : ((insn.scale == 0x59) ? "*" : "/"));
                out << "    {\n";
                out << "        " << ftype << " rhs = 0;\n";
                out << "        mem.read_bytes(0x" << std::hex << insn.target_addr << std::dec
                    << "ULL, &rhs, " << bytes << ");\n";
                out << "        ctx.xmm[" << d << "]" << field << " = ctx.xmm[" << v << "]" << field
                    << " " << op_str << " rhs;\n";
                out << "    }\n";
                break;
            }
            case OpKind::Vec128BitwiseMem: {
                const int d = static_cast<int>(insn.dst_reg);
                const char* op_str = (insn.scale == 0x54) ? "&=" : ((insn.scale == 0x56) ? "|=" : "^=");
                out << "    {\n";
                out << "        uint64_t rhs[2]{};\n";
                out << "        mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), rhs, 16);\n";
                out << "        for (int i = 0; i < 2; ++i) ctx.xmm[" << d << "].u64[i] " << op_str << " rhs[i];\n";
                out << "    }\n";
                break;
            }
            case OpKind::MovXmm128Mem:
                out << "    mem.read_bytes(ctx.regs[" << static_cast<int>(insn.src_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &ctx.xmm["
                    << static_cast<int>(insn.dst_reg) << "], 16);\n";
                break;
            case OpKind::MovMemXmm128:
                out << "    mem.write_bytes(ctx.regs[" << static_cast<int>(insn.dst_reg)
                    << "] + static_cast<int64_t>(" << insn.imm << "LL), &ctx.xmm["
                    << static_cast<int>(insn.src_reg) << "], 16);\n";
                break;
            case OpKind::AddpsRegReg:
            case OpKind::SubpsRegReg:
            case OpKind::MulpsRegReg:
            case OpKind::DivpsRegReg: {
                const char* op_str = (insn.kind == OpKind::AddpsRegReg) ? "+="
                    : ((insn.kind == OpKind::SubpsRegReg) ? "-="
                    : ((insn.kind == OpKind::MulpsRegReg) ? "*=" : "/="));
                out << "    for (int i = 0; i < 4; ++i) ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "].f32[i] " << op_str << " ctx.xmm[" << static_cast<int>(insn.src_reg) << "].f32[i];\n";
                break;
            }
            case OpKind::AndpsRegReg:
            case OpKind::OrpsRegReg: {
                const char* op_str = (insn.kind == OpKind::AndpsRegReg) ? "&=" : "|=";
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[0] " << op_str << " ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u64[0];\n";
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "].u64[1] " << op_str << " ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u64[1];\n";
                break;
            }
            case OpKind::VexXmmLoad:
            case OpKind::VexXmmStore: {
                const bool load = insn.kind == OpKind::VexXmmLoad;
                const int reg = load ? insn.dst_reg : insn.src_reg;
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                if (load) {
                    out << "    mem.read_bytes(" << addr << ", &ctx.xmm[" << reg << "], 16);\n";
                    out << "    ctx.ymm_hi[" << reg << "] = {};\n";
                } else {
                    out << "    mem.write_bytes(" << addr << ", &ctx.xmm[" << reg << "], 16);\n";
                }
                break;
            }
            case OpKind::VexInt128:
            case OpKind::VexUnpackLowDword:
            case OpKind::VexUnpackHighDword:
            case OpKind::VexInt256: {
                const int d = insn.dst_reg, a = insn.scale, b = insn.src_reg;
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    { uint64_t lhs[4]{}, rhs[4]{}, result[4]{};\n";
                if (insn.kind == OpKind::VexUnpackLowDword) {
                    out << "      { const auto* l=reinterpret_cast<const uint32_t*>(&ctx.xmm[" << a
                        << "]); const auto* r=reinterpret_cast<const uint32_t*>(&ctx.xmm[" << b
                        << "]); auto* o=reinterpret_cast<uint32_t*>(result); o[0]=l[0]; o[1]=r[0]; o[2]=l[1]; o[3]=r[1]; }\n";
                } else if (insn.kind == OpKind::VexUnpackHighDword) {
                    out << "      { const auto* l=reinterpret_cast<const uint32_t*>(&ctx.xmm[" << a << "]); ";
                    if (insn.index_reg == 0xFE)
                        out << "const auto* r=reinterpret_cast<const uint32_t*>(&ctx.xmm[" << b << "]); ";
                    else
                        out << "uint32_t rhs_words[4]{}; mem.read_bytes(" << addr << ", rhs_words, 16); const auto* r=rhs_words; ";
                    out << "auto* o=reinterpret_cast<uint32_t*>(result); o[0]=l[2]; o[1]=r[2]; o[2]=l[3]; o[3]=r[3]; }\n";
                } else if (insn.imm == 1) {
                    out << "      uint8_t bytes[4]{}; ";
                    if (insn.index_reg == 0xFE)
                        out << "for (int i=0;i<4;++i) bytes[i] = ctx.xmm[" << b << "].u8[i];\n";
                    else out << "mem.read_bytes(" << addr << ", bytes, " << (insn.kind == OpKind::VexInt128 ? 2 : 4) << ");\n";
                    out << "      for (int i=0;i<4;++i) result[i] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(bytes[i])));\n";
                } else if (insn.imm == 2) {
                    if (insn.index_reg == 0xFE) out << "      rhs[0] = ctx.xmm[" << b << "].u64[0];\n";
                    else out << "      rhs[0] = mem.read64(" << addr << ");\n";
                    out << "      for (int i=0;i<4;++i) result[i] = rhs[0];\n";
                } else {
                    out << "      lhs[0]=ctx.xmm[" << a << "].u64[0]; lhs[1]=ctx.xmm[" << a << "].u64[1]; "
                        << "lhs[2]=ctx.ymm_hi[" << a << "].u64[0]; lhs[3]=ctx.ymm_hi[" << a << "].u64[1];\n";
                    if (insn.index_reg == 0xFE)
                        out << "      rhs[0]=ctx.xmm[" << b << "].u64[0]; rhs[1]=ctx.xmm[" << b << "].u64[1]; "
                            << "rhs[2]=ctx.ymm_hi[" << b << "].u64[0]; rhs[3]=ctx.ymm_hi[" << b << "].u64[1];\n";
                    else out << "      mem.read_bytes(" << addr << ", rhs, " << (insn.kind == OpKind::VexInt128 ? 16 : 32) << ");\n";
                    if (insn.imm == 3)
                        out << "      for(int i=0;i<4;++i) { uint64_t lo=static_cast<uint32_t>(lhs[i])==static_cast<uint32_t>(rhs[i]) ? 0xffffffffULL : 0; "
                            << "uint64_t hi=(lhs[i]>>32)==(rhs[i]>>32) ? 0xffffffff00000000ULL : 0; result[i]=lo|hi; }\n";
                    else if (insn.imm == 7) {
                        out << "      { auto* l=reinterpret_cast<const uint8_t*>(lhs); auto* r=reinterpret_cast<const uint8_t*>(rhs); auto* o=reinterpret_cast<uint8_t*>(result); "
                               "for(int i=0;i<32;++i) o[i]=(r[i]&0x80)?0:l[(i&~15)+(r[i]&15)]; }\n";
                    } else if (insn.imm == 8) {
                        out << "      { auto* l=reinterpret_cast<const uint8_t*>(lhs); auto* r=reinterpret_cast<const uint8_t*>(rhs); auto* o=reinterpret_cast<uint8_t*>(result); "
                               "for(int i=0;i<32;++i) o[i]=static_cast<uint8_t>(l[i]+r[i]); }\n";
                    } else if (insn.imm == 9) {
                        out << "      result[0]=lhs[0]; result[1]=rhs[0]; result[2]=lhs[2]; result[3]=rhs[2];\n";
                    } else if (insn.imm == 10 || insn.imm == 11 || insn.imm == 13) {
                        out << "      { auto* l=reinterpret_cast<const uint8_t*>(lhs); auto* r=reinterpret_cast<const uint8_t*>(rhs); auto* o=reinterpret_cast<uint8_t*>(result); ";
                        if (insn.imm == 10) out << "for(int i=0;i<32;++i) o[i]=l[i]>r[i]?l[i]:r[i];";
                        else if (insn.imm == 11) out << "for(int i=0;i<32;++i) o[i]=l[i]==r[i]?255:0;";
                        else out << "for(int i=0;i<32;++i) o[i]=static_cast<int8_t>(l[i])>static_cast<int8_t>(r[i])?255:0;";
                        out << " }\n";
                    } else {
                        const char* op = insn.imm == 4 ? "+" : insn.imm == 5 ? "-" : insn.imm == 12 ? "|" : insn.imm == 14 ? "&" : "^";
                        out << "      for(int i=0;i<4;++i) result[i]=lhs[i]" << op << "rhs[i];\n";
                    }
                }
                if (insn.kind == OpKind::VexInt128 || insn.kind == OpKind::VexUnpackLowDword ||
                    insn.kind == OpKind::VexUnpackHighDword) out << "      result[2]=0; result[3]=0;\n";
                out << "      ctx.xmm[" << d << "].u64[0]=result[0]; ctx.xmm[" << d << "].u64[1]=result[1]; "
                    << "ctx.ymm_hi[" << d << "].u64[0]=result[2]; ctx.ymm_hi[" << d << "].u64[1]=result[3]; }\n";
                break;
            }
            case OpKind::VexHalfPsLoad:
            case OpKind::VexMovIntLoad: {
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                const int d = insn.dst_reg;
                if (insn.kind == OpKind::VexMovIntLoad) {
                    out << "    { ctx.xmm[" << d << "] = {}; mem.read_bytes(" << addr
                        << ", &ctx.xmm[" << d << "], " << (insn.is_64bit ? 8 : 4) << "); ctx.ymm_hi[" << d << "] = {}; }\n";
                } else {
                    out << "    { auto value = ctx.xmm[" << int(insn.src_reg) << "]; mem.read_bytes(" << addr
                        << ", &value.u64[" << (insn.scale == 0x16 ? 1 : 0) << "], 8); ctx.xmm[" << d
                        << "] = value; ctx.ymm_hi[" << d << "] = {}; }\n";
                }
                break;
            }
            case OpKind::VexShiftWordImm: {
                const int d = insn.dst_reg, src = insn.src_reg;
                out << "    { auto lo=ctx.xmm[" << src << "]; auto hi=ctx.ymm_hi[" << src << "]; "
                    << "const unsigned n=" << (insn.imm & 255) << "; "
                    << "for(int i=0;i<8;++i) { ";
                const char* op = insn.scale == 6 ? "shl" : insn.scale == 2 ? "shr" : "sar";
                out << "auto shift=[&](uint16_t x)->uint16_t { ";
                if (insn.scale == 6) out << "return n>=16?0:static_cast<uint16_t>(x<<n);";
                else if (insn.scale == 2) out << "return n>=16?0:static_cast<uint16_t>(x>>n);";
                else out << "return static_cast<uint16_t>(static_cast<int16_t>(x) >> (n>=16?15:n));";
                out << " }; lo.u16[i]=shift(lo.u16[i]); hi.u16[i]=shift(hi.u16[i]); } "
                    << "ctx.xmm[" << d << "]=lo; ";
                if (insn.is_64bit) out << "ctx.ymm_hi[" << d << "]=hi; }\n";
                else out << "ctx.ymm_hi[" << d << "]={}; }\n";
                (void)op;
                break;
            }
            case OpKind::VexYmmMove:
                out << "    ctx.xmm[" << static_cast<int>(insn.dst_reg) << "] = ctx.xmm[" << static_cast<int>(insn.src_reg)
                    << "]; ctx.ymm_hi[" << static_cast<int>(insn.dst_reg) << "] = ctx.ymm_hi["
                    << static_cast<int>(insn.src_reg) << "];\n";
                break;
            case OpKind::VexYmmLoad:
            case OpKind::VexYmmStore: {
                const bool load = insn.kind == OpKind::VexYmmLoad;
                const int reg = load ? insn.dst_reg : insn.src_reg;
                const std::string addr = insn.index_reg == 0xFF ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.index_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                if (load) {
                    out << "    mem.read_bytes(" << addr << ", &ctx.xmm[" << reg << "], 16);\n";
                    out << "    mem.read_bytes((" << addr << ") + 16, &ctx.ymm_hi[" << reg << "], 16);\n";
                } else {
                    out << "    mem.write_bytes(" << addr << ", &ctx.xmm[" << reg << "], 16);\n";
                    out << "    mem.write_bytes((" << addr << ") + 16, &ctx.ymm_hi[" << reg << "], 16);\n";
                }
                break;
            }
            case OpKind::VexShufpdRegImm: {
                const int d = insn.dst_reg, a = insn.index_reg, b = insn.src_reg;
                const unsigned mask = static_cast<unsigned>(insn.imm);
                out << "    { const auto a0 = ctx.xmm[" << a << "]; const auto b0 = ctx.xmm[" << b << "];\n";
                if (insn.scale == 32)
                    out << "      const auto a1 = ctx.ymm_hi[" << a << "]; const auto b1 = ctx.ymm_hi[" << b << "];\n";
                out << "      ctx.xmm[" << d << "].u64[0] = a0.u64[" << (mask & 1)
                    << "]; ctx.xmm[" << d << "].u64[1] = b0.u64[" << ((mask >> 1) & 1) << "];\n";
                if (insn.scale == 32)
                    out << "      ctx.ymm_hi[" << d << "].u64[0] = a1.u64[" << ((mask >> 2) & 1)
                        << "]; ctx.ymm_hi[" << d << "].u64[1] = b1.u64[" << ((mask >> 3) & 1) << "];\n";
                else out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexInsertf128RegImm: {
                const int d = insn.dst_reg, a = insn.index_reg, b = insn.src_reg;
                out << "    { const auto low = ctx.xmm[" << a << "]; const auto high = ctx.ymm_hi[" << a
                    << "]; const auto insert = ctx.xmm[" << b << "];\n";
                out << "      ctx.xmm[" << d << "] = " << ((insn.imm & 1) ? "low" : "insert")
                    << "; ctx.ymm_hi[" << d << "] = " << ((insn.imm & 1) ? "insert" : "high") << "; }\n";
                break;
            }
            case OpKind::VexInsertpsRegImm: {
                const unsigned mask = static_cast<unsigned>(insn.imm) & 255;
                const unsigned source = (mask >> 6) & 3, dest = (mask >> 4) & 3;
                out << "    {\n        uint32_t lanes[4]; std::memcpy(lanes, &ctx.xmm["
                    << static_cast<int>(insn.index_reg) << "], 16);\n";
                out << "        lanes[" << dest << "] = ctx.xmm[" << static_cast<int>(insn.src_reg)
                    << "].u32[" << source << "];\n";
                for (unsigned i = 0; i < 4; ++i)
                    if (mask & (1u << i)) out << "        lanes[" << i << "] = 0;\n";
                out << "        std::memcpy(&ctx.xmm[" << static_cast<int>(insn.dst_reg)
                    << "], lanes, 16);\n    }\n";
                break;
            }
            case OpKind::VexDppsRegImm: {
                const int d = insn.dst_reg, a = insn.index_reg, b = insn.src_reg;
                const uint8_t mask = static_cast<uint8_t>(insn.imm);
                out << "    {\n        float products[4]{};\n";
                for (int i = 0; i < 4; ++i) {
                    if (mask & (1u << (i + 4)))
                        out << "        products[" << i << "] = ctx.xmm[" << a << "].f32[" << i
                            << "] * ctx.xmm[" << b << "].f32[" << i << "];\n";
                }
                out << "        const float sum = (products[0] + products[1]) + (products[2] + products[3]);\n";
                for (int i = 0; i < 4; ++i)
                    out << "        ctx.xmm[" << d << "].f32[" << i << "] = "
                        << ((mask & (1u << i)) ? "sum" : "0.0f") << ";\n";
                out << "    }\n";
                break;
            }
            case OpKind::VexShufpsRegImm: {
                const int d = insn.dst_reg, a = insn.index_reg, b = insn.src_reg;
                const uint8_t mask = static_cast<uint8_t>(insn.imm);
                out << "    {\n        const uint32_t tmp[4] = { ";
                for (int i = 0; i < 4; ++i) {
                    if (i) out << ", ";
                    out << "ctx.xmm[" << (i < 2 ? a : b) << "].u32[" << ((mask >> (2 * i)) & 3) << "]";
                }
                out << " };\n        for (int i = 0; i < 4; ++i) ctx.xmm[" << d
                    << "].u32[i] = tmp[i];\n    }\n";
                break;
            }
            case OpKind::VexPshufdRegImm: {
                const int d = insn.dst_reg, s = insn.src_reg;
                const uint8_t mask = static_cast<uint8_t>(insn.imm);
                out << "    { const auto low = ctx.xmm[" << s << "];";
                if (insn.is_64bit) out << " const auto high = ctx.ymm_hi[" << s << "];";
                out << "\n";
                for (int i = 0; i < 4; ++i) {
                    const int lane = (mask >> (2 * i)) & 3;
                    out << "      ctx.xmm[" << d << "].u32[" << i << "] = low.u32[" << lane << "];\n";
                    if (insn.is_64bit)
                        out << "      ctx.ymm_hi[" << d << "].u32[" << i << "] = high.u32[" << lane << "];\n";
                }
                if (!insn.is_64bit) out << "      ctx.ymm_hi[" << d << "] = {};\n";
                out << "    }\n";
                break;
            }
            case OpKind::ShufpsXmmImm:
            case OpKind::PshufdXmmImm: {
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                const uint8_t imm8 = static_cast<uint8_t>(insn.imm);
                const int l0 = (imm8 >> 0) & 3;
                const int l1 = (imm8 >> 2) & 3;
                const int l2 = (imm8 >> 4) & 3;
                const int l3 = (imm8 >> 6) & 3;
                out << "    {\n";
                if (insn.kind == OpKind::ShufpsXmmImm) {
                    out << "        const uint32_t tmp[4] = { ctx.xmm[" << d << "].u32[" << l0 << "], ctx.xmm[" << d << "].u32[" << l1
                        << "], ctx.xmm[" << s << "].u32[" << l2 << "], ctx.xmm[" << s << "].u32[" << l3 << "] };\n";
                } else {
                    out << "        const uint32_t tmp[4] = { ctx.xmm[" << s << "].u32[" << l0 << "], ctx.xmm[" << s << "].u32[" << l1
                        << "], ctx.xmm[" << s << "].u32[" << l2 << "], ctx.xmm[" << s << "].u32[" << l3 << "] };\n";
                }
                out << "        for (int i = 0; i < 4; ++i) ctx.xmm[" << d << "].u32[i] = tmp[i];\n";
                out << "    }\n";
                break;
            }
            case OpKind::PshufbXmmReg:
            case OpKind::PshufbXmmMem: {
                const int d = static_cast<int>(insn.dst_reg);
                out << "    {\n        uint8_t src[16];\n";
                if (insn.kind == OpKind::PshufbXmmReg) {
                    out << "        std::memcpy(src, ctx.xmm[" << static_cast<int>(insn.src_reg) << "].u8, 16);\n";
                } else {
                    out << "        mem.read_bytes(" << mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp)
                        << ", src, 16);\n";
                }
                out << "        uint8_t dst[16];\n        std::memcpy(dst, ctx.xmm[" << d << "].u8, 16);\n";
                out << "        for (int i = 0; i < 16; ++i) { const uint8_t ctl = src[i]; ctx.xmm[" << d
                    << "].u8[i] = (ctl & 0x80) ? 0 : dst[ctl & 0x0F]; }\n    }\n";
                break;
            }
            case OpKind::MovbeRegMem:
            case OpKind::MovbeMemReg: {
                const int d = static_cast<int>(insn.dst_reg);
                const int bytes = static_cast<int>(insn.imm);
                const std::string addr = insn.src_reg == 0xFF
                    ? hex64(insn.target_addr) + "ULL"
                    : mem_addr_expr(insn.src_reg, insn.mem_index, insn.mem_scale, insn.mem_disp);
                out << "    {\n        uint8_t raw[" << bytes << "]{};\n";
                if (insn.kind == OpKind::MovbeRegMem) {
                    out << "        mem.read_bytes(" << addr << ", raw, " << bytes << ");\n";
                    out << "        uint64_t value = 0;\n        for (int i = 0; i < " << bytes << "; ++i) value = (value << 8) | raw[i];\n";
                    if (bytes == 2) {
                        out << "        ctx.regs[" << d << "] = (ctx.regs[" << d << "] & ~0xFFFFULL) | value;\n";
                    } else if (bytes == 4) {
                        out << "        ctx.regs[" << d << "] = static_cast<uint32_t>(value);\n";
                    } else {
                        out << "        ctx.regs[" << d << "] = value;\n";
                    }
                } else {
                    out << "        const uint64_t value = ctx.regs[" << d << "];\n";
                    out << "        for (int i = 0; i < " << bytes << "; ++i) raw[i] = static_cast<uint8_t>(value >> (8 * (" << (bytes - 1) << " - i)));\n";
                    out << "        mem.write_bytes(" << addr << ", raw, " << bytes << ");\n";
                }
                out << "    }\n";
                break;
            }
            case OpKind::MinssXmmXmm:
            case OpKind::MaxssXmmXmm:
            case OpKind::MinsdXmmXmm:
            case OpKind::MaxsdXmmXmm: {
                const bool is_dbl = (insn.kind == OpKind::MinsdXmmXmm || insn.kind == OpKind::MaxsdXmmXmm);
                const bool is_min = (insn.kind == OpKind::MinssXmmXmm || insn.kind == OpKind::MinsdXmmXmm);
                const char* field = is_dbl ? ".f64[0]" : ".f32[0]";
                const char* cmp = is_min ? "<" : ">";
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                out << "    ctx.xmm[" << d << "]" << field << " = (ctx.xmm[" << d << "]" << field
                    << " " << cmp << " ctx.xmm[" << s << "]" << field << ") ? ctx.xmm[" << d << "]" << field
                    << " : ctx.xmm[" << s << "]" << field << ";\n";
                break;
            }
            case OpKind::MinpsXmmXmm:
            case OpKind::MaxpsXmmXmm: {
                const char* cmp = (insn.kind == OpKind::MinpsXmmXmm) ? "<" : ">";
                const int d = static_cast<int>(insn.dst_reg);
                const int s = static_cast<int>(insn.src_reg);
                out << "    for (int i = 0; i < 4; ++i) ctx.xmm[" << d << "].f32[i] = (ctx.xmm[" << d
                    << "].f32[i] " << cmp << " ctx.xmm[" << s << "].f32[i]) ? ctx.xmm[" << d
                    << "].f32[i] : ctx.xmm[" << s << "].f32[i];\n";
                break;
            }
            case OpKind::RepMovs: {
                const int64_t step = insn.imm > 0 ? insn.imm : 1;
                out << "    {\n"
                    << "        const uint64_t count = ctx.rcx();\n"
                    << "        for (uint64_t i = 0; i < count; ++i) {\n"
                    << "            uint8_t buf[8]{};\n"
                    << "            mem.read_bytes(ctx.rsi(), buf, " << step << ");\n"
                    << "            mem.write_bytes(ctx.rdi(), buf, " << step << ");\n"
                    << "            ctx.rsi() += " << step << ";\n"
                    << "            ctx.rdi() += " << step << ";\n"
                    << "        }\n"
                    << "        ctx.rcx() = 0;\n"
                    << "    }\n";
                break;
            }
            case OpKind::RepStos: {
                const int64_t step = insn.imm > 0 ? insn.imm : 1;
                out << "    {\n"
                    << "        const uint64_t count = ctx.rcx();\n"
                    << "        const uint64_t val = ctx.rax();\n"
                    << "        for (uint64_t i = 0; i < count; ++i) {\n"
                    << "            mem.write_bytes(ctx.rdi(), &val, " << step << ");\n"
                    << "            ctx.rdi() += " << step << ";\n"
                    << "        }\n"
                    << "        ctx.rcx() = 0;\n"
                    << "    }\n";
                break;
            }
            case OpKind::Syscall:
                out << "    ps4::runtime::orbis::orbis_syscall(ctx, mem);\n";
                break;
            case OpKind::Int3:
            case OpKind::Unknown:
                out << "    // unhandled opcode at " << hex64(insn.address) << "\n";
                break;
        }
    }

    out << "}\n";
    return out.str();
}

void CppEmitter::emit_project(
    const loader::Ps4Binary& bin,
    const std::vector<lifter::LiftedFunction>& functions,
    const loader::NidResolver& resolver,
    const std::string& output_dir,
    const EmitOptions& opts) {

    fs::create_directories(output_dir);

    std::unordered_map<uint64_t, std::string> call_targets;
    for (const auto& fn : functions) {
        call_targets[fn.start_addr] = fn.name;
    }
    for (const auto& sym : bin.symbols) {
        // NID resolution is only for unresolved imports. A statically linked
        // module contributes defined symbols with the same NID; mapping those
        // addresses to HLE would silently override the linked implementation.
        if (sym.is_imported && sym.address != 0) {
            if (auto hle = resolver.resolve_symbol(sym.name)) {
                call_targets[sym.address] = hle->hle_stub_name;
            }
        }
    }
    for (const auto& rel : bin.relocations) {
        if (rel.type == loader::R_X86_64_RELATIVE) {
            const auto target = call_targets.find(static_cast<uint64_t>(rel.addend));
            if (target != call_targets.end()) call_targets[rel.offset] = target->second;
        }
    }
    std::vector<std::pair<std::string, std::string>> unresolved_imports;
    for (const auto& rel : bin.relocations) {
        if ((rel.type == loader::R_X86_64_JUMP_SLOT || rel.type == loader::R_X86_64_GLOB_DAT) &&
            !rel.symbol_name.empty()) {
            if (auto hle = resolver.resolve_symbol(rel.symbol_name)) {
                call_targets[rel.offset] = hle->hle_stub_name;
            } else {
                const std::string name = "unresolved_import_" + std::to_string(rel.offset);
                std::string symbol;
                for (const char c : rel.symbol_name) {
                    const bool safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                                      (c >= '0' && c <= '9') || c == '#' || c == '+' || c == '-' || c == '_';
                    symbol += safe ? c : '?';
                }
                call_targets[rel.offset] = name;
                unresolved_imports.emplace_back(name, symbol + " at " + hex64(rel.offset));
            }
        }
    }
    // A direct CALL may target a lifted PLT thunk. Resolve its RIP-relative
    // slot too, so the lifted thunk cannot hide an HLE binding behind its body.
    std::unordered_set<uint64_t> checked_thunks;
    for (const auto& fn : functions) {
        for (const auto& insn : fn.insns) {
            if (insn.kind != lifter::OpKind::CallRel32 ||
                !checked_thunks.insert(insn.target_addr).second) continue;
            const auto* seg = bin.find_segment_for_vaddr(insn.target_addr);
            if (!seg || !seg->is_executable()) continue;
            const uint64_t offset = insn.target_addr - seg->vaddr;
            if (offset > seg->data.size() || seg->data.size() - static_cast<size_t>(offset) < 6) continue;
            const auto* code = seg->data.data() + static_cast<size_t>(offset);
            if (code[0] != 0xFF || code[1] != 0x25) continue;
            int32_t disp = 0;
            std::memcpy(&disp, code + 2, sizeof(disp));
            const uint64_t slot = static_cast<uint64_t>(static_cast<int64_t>(insn.target_addr + 6) + disp);
            if (auto it = call_targets.find(slot); it != call_targets.end()) {
                call_targets[insn.target_addr] = it->second;
            }
        }
    }
    // A PLT thunk can also be reached through an indirect function pointer,
    // so bind the lifted thunk address itself when its tail jump targets a
    // relocation slot already resolved to an HLE handler.
    for (const auto& fn : functions) {
        for (const auto& insn : fn.insns) {
            if (insn.kind != lifter::OpKind::JmpRipRelMem) continue;
            if (auto it = call_targets.find(insn.target_addr); it != call_targets.end()) {
                call_targets[fn.start_addr] = it->second;
                break;
            }
        }
    }
    // Address-specific bindings from static module linking are authoritative:
    // they must win over a PLT slot that points back to the exported guest body.
    for (const auto& [address, hle_stub] : bin.hle_overrides) {
        call_targets[address] = hle_stub;
    }

    std::ofstream cpp(fs::path(output_dir) / "recompiled_main.cpp");
    if (!cpp) {
        throw std::runtime_error("Failed to create recompiled_main.cpp");
    }

    cpp << "// Auto-generated PS4 Static Recompilation Output\n";
    cpp << "// Source binary: " << bin.source_path << "\n\n";
    cpp << "#include \"runtime/cpu_context.hpp\"\n";
    cpp << "#include \"runtime/logger.hpp\"\n";
    cpp << "#include \"runtime/orbis_hle.hpp\"\n";
    cpp << "#include \"runtime/sync_manager.hpp\"\n";
    cpp << "#include \"runtime/vfs_device.hpp\"\n";
    cpp << "#include \"runtime/heap_allocator.hpp\"\n";
    cpp << "#include \"runtime/gpu_backend.hpp\"\n";
    cpp << "#include <bit>\n";
    cpp << "#include <cmath>\n";
    cpp << "#include <cstring>\n";
    cpp << "#include <filesystem>\n";
    cpp << "#include <iostream>\n#include <stdexcept>\n\n";
    cpp << "#include <iomanip>\n#include <sstream>\n";
    cpp << "#include <string>\n\n";

    auto emit_unresolved_imports = [&](std::ostream& stream) {
        for (const auto& [name, symbol] : unresolved_imports) {
            stream << "inline void " << name
                   << "(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace& mem) { std::string detail = \" rdi=\" + std::to_string(ctx.rdi()) + \" rsi=\" + std::to_string(ctx.rsi()) + \" rdx=\" + std::to_string(ctx.rdx()) + \" rcx=\" + std::to_string(ctx.rcx()) + \" r8=\" + std::to_string(ctx.regs[8]) + \" r9=\" + std::to_string(ctx.regs[9]); try { detail += \" arg0[0]=\" + std::to_string(mem.read64(ctx.rdi())) + \" arg0[1]=\" + std::to_string(mem.read64(ctx.rdi() + 8)); } catch (...) {} throw std::runtime_error(std::string(\"Unresolved import "
                   << symbol << "\") + detail); }\n";
        }
    };
    constexpr size_t functions_per_file = 256;
    const bool split_functions = functions.size() > functions_per_file;
    size_t part_count = 0;
    if (split_functions) {
        std::ostringstream declarations;
        if (!declarations) throw std::runtime_error("Failed to create function declarations");
        declarations << "#pragma once\n#include \"runtime/cpu_context.hpp\"\n#include <stdexcept>\n";
        emit_unresolved_imports(declarations);
        for (const auto& fn : functions) {
            declarations << "void " << fn.name << "(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace& mem);\n";
        }
        write_generated_unit(fs::path(output_dir) / "recompiled_functions.hpp", declarations.str());
        cpp << "#include \"recompiled_functions.hpp\"\n\n";
        for (size_t i = 0; i < functions.size();) {
            const auto unit_path = fs::path(output_dir) / ("recompiled_part_" + std::to_string(part_count++) + ".cpp");
            std::ostringstream unit;
            unit << "#include \"recompiled_functions.hpp\"\n"
                    "#include \"runtime/logger.hpp\"\n#include \"runtime/orbis_hle.hpp\"\n"
                    "#include \"runtime/sync_manager.hpp\"\n#include <bit>\n#include <cmath>\n#include <cstring>\n#include <stdexcept>\n\n";
            size_t count = 0;
            while (i < functions.size() && count < functions_per_file) {
                unit << emit_function_cpp(functions[i++], call_targets, bin.early_global_publications,
                                           bin.early_call_moves) << "\n";
                ++count;
                // Large guest functions can expand to hundreds of kilobytes.
                // Bound each translation unit to keep compiler memory use manageable.
                if (unit.tellp() >= std::streampos(4 * 1024 * 1024)) break;
            }
            write_generated_unit(unit_path, unit.str());
        }
    } else {
        emit_unresolved_imports(cpp);
        for (const auto& fn : functions) {
            cpp << "void " << fn.name << "(ps4::runtime::CpuContext& ctx, ps4::runtime::MemorySpace& mem);\n";
        }
        cpp << "\n";
        for (const auto& fn : functions)
            cpp << emit_function_cpp(fn, call_targets, bin.early_global_publications,
                                     bin.early_call_moves) << "\n";
    }

    std::string entry_fn;
    for (const auto& fn : functions) {
        if (fn.start_addr == bin.entry_point) { entry_fn = fn.name; break; }
    }
    std::vector<std::string> startup_fns;
    for (const auto address : bin.startup_functions) {
        const auto it = std::find_if(functions.begin(), functions.end(),
            [address](const auto& fn) { return fn.start_addr == address; });
        if (it == functions.end()) throw std::runtime_error("PRX startup function was not lifted");
        startup_fns.push_back(it->name);
    }
    uint64_t image_end = 0x400000;
    for (const auto& seg : bin.segments) {
        if (seg.memsz > UINT64_MAX - seg.vaddr) throw std::runtime_error("Guest segment address overflow");
        image_end = std::max(image_end, seg.vaddr + seg.memsz);
    }
    constexpr uint64_t runtime_reserve = 32 * 1024 * 1024;
    constexpr uint64_t runtime_stack_headroom = 64 * 1024;
    constexpr uint64_t runtime_heap_offset = 16 * 1024 * 1024;
    if (image_end > UINT64_MAX - runtime_reserve) throw std::runtime_error("Guest image size overflow");
    cpp << "static void load_segments(ps4::runtime::MemorySpace& mem) {\n";
    for (size_t s = 0; s < bin.segments.size(); ++s) {
        const auto& seg = bin.segments[s];
        if (seg.memsz) {
            const unsigned prot = (seg.is_readable() ? 1 : 0) | (seg.is_writable() ? 2 : 0) | (seg.is_executable() ? 4 : 0);
            cpp << "    mem.add_region({" << hex64(seg.vaddr) << "ULL, " << hex64(seg.vaddr + seg.memsz)
                << "ULL, 0, " << prot << ", 0, 0x10});\n";
        }
        if (seg.data.empty()) continue;
        cpp << "    {\n";
        cpp << "        static const uint8_t seg" << s << "_data[] = {";
        for (size_t b = 0; b < seg.data.size(); ++b) {
            if (b > 0) cpp << ",";
            cpp << static_cast<unsigned>(seg.data[b]);
        }
        cpp << "};\n";
        cpp << "        mem.write_bytes(" << hex64(seg.vaddr) << "ULL, seg" << s << "_data, sizeof(seg" << s << "_data));\n";
        cpp << "    }\n";
    }
    cpp << "}\n\n";

    cpp << "static void apply_relocations(ps4::runtime::MemorySpace& mem) {\n";
    cpp << "    (void)mem;\n";
    const auto is_stack_guard = [](const auto& rel) {
        return rel.symbol_name == "__stack_chk_guard" || rel.symbol_name.rfind("f7uOxY9mM1U#", 0) == 0;
    };
    const auto relocates_stack_guard = [&](const auto& rel) {
        return (rel.type == loader::R_X86_64_64 || rel.type == loader::R_X86_64_GLOB_DAT) && is_stack_guard(rel);
    };
    if (std::any_of(bin.relocations.begin(), bin.relocations.end(), relocates_stack_guard)) {
        cpp << "    mem.write64(" << hex64(image_end + 0x100) << "ULL, 0x9e3779b97f4a7c00ULL);\n";
    }
    cpp << "    { static constexpr uint64_t relative[][2] = {\n";
    bool has_relative = false;
    for (const auto& rel : bin.relocations) {
        if (rel.type != loader::R_X86_64_RELATIVE) continue;
        has_relative = true;
        cpp << "        {" << hex64(rel.offset) << "ULL, " << hex64(static_cast<uint64_t>(rel.addend)) << "ULL},\n";
    }
    if (!has_relative) cpp << "        {0, 0},\n";
    cpp << "    }; ";
    if (has_relative) cpp << "for (const auto& r : relative) mem.write64(r[0], r[1]); ";
    cpp << "}\n";
    for (const auto& rel : bin.relocations) {
        if (relocates_stack_guard(rel)) {
            cpp << "    mem.write64(" << hex64(rel.offset) << "ULL, "
                << hex64(image_end + 0x100 + rel.addend) << "ULL);\n";
        } else if (rel.type == loader::R_X86_64_JUMP_SLOT || rel.type == loader::R_X86_64_GLOB_DAT) {
            cpp << "    // dynamic slot " << hex64(rel.offset) << " -> " << rel.symbol_name << "\n";
        }
    }
    cpp << "}\n\n";

    cpp << "static void register_recompiled_functions() {\n";
    for (const auto& fn : functions) {
        cpp << "    ps4::runtime::SyncManager::instance().register_function("
            << hex64(fn.start_addr) << "ULL, &" << fn.name << ");\n";
    }
    cpp << "}\n\n";

    cpp << "int main() {\n";
    cpp << "    auto& logger = ps4::runtime::RuntimeLogger::instance();\n";
    cpp << "    logger.initialize_console();\n";
    cpp << "    logger.log(ps4::runtime::LogLevel::Info, \"Boot\", \"Inicializando " << opts.project_name << "\");\n";
    cpp << "    register_recompiled_functions();\n";
    cpp << "    if (std::filesystem::exists(\"data.pak\")) {\n";
    cpp << "        static constexpr uint8_t kMask[32] = {\n";
    cpp << "            0xA3,0x19,0x7E,0x44,0x91,0xC2,0x0F,0x58,0x3B,0xE6,0x27,0x8D,0x12,0x6A,0xF4,0x99,\n";
    cpp << "            0x51,0x8C,0x3E,0xD5,0x70,0x2B,0xA8,0x61,0x9E,0x04,0x4D,0xB7,0xC9,0x32,0x85,0x1F\n";
    cpp << "        };\n";
    cpp << "        const auto derived = ps4::vfs::derive_key(\"" << opts.project_name << "\");\n";
    cpp << "        ps4::vfs::Key256 key{};\n";
    cpp << "        for (size_t i = 0; i < 32; ++i) key[i] = derived[i] ^ kMask[i];\n";
    cpp << "        ps4::runtime::VfsDevice::instance().mount_pak(\"data.pak\", key);\n";
    cpp << "        logger.log(ps4::runtime::LogLevel::Info, \"VFS\", \"data.pak montado\");\n";
    cpp << "    } else {\n";
    cpp << "        logger.log(ps4::runtime::LogLevel::Warn, \"VFS\", \"data.pak ausente; assets podem não carregar\");\n";
    cpp << "    }\n";
    cpp << "    ps4::runtime::CpuContext ctx{};\n";
    cpp << "    ps4::runtime::MemorySpace mem(" << (image_end + runtime_reserve) << "ULL, 0);\n";
    cpp << "    load_segments(mem);\n";
    cpp << "    logger.log(ps4::runtime::LogLevel::Info, \"Memory\", \"Segmentos ELF carregados\");\n";
    const uint64_t heap_begin = (image_end + runtime_heap_offset + 0x3fff) & ~0x3fffULL;
    const uint64_t heap_end = heap_begin + 8 * 1024 * 1024;
    const uint64_t map_end = image_end + runtime_reserve - 0x100000;
    cpp << "    ps4::runtime::HeapAllocator::instance().configure(" << hex64(heap_begin) << "ULL, " << hex64(heap_end) << "ULL);\n";
    cpp << "    mem.add_region({" << hex64(heap_begin) << "ULL, " << hex64(heap_end) << "ULL, 0, 3, 0, 0x11});\n";
    cpp << "    mem.add_region({" << hex64(map_end) << "ULL, " << hex64(image_end + runtime_reserve) << "ULL, 0, 3, 0, 0x14});\n";
    cpp << "    mem.configure_dynamic_range(" << hex64(heap_end) << "ULL, " << hex64(map_end) << "ULL);\n";
    cpp << "    const uint64_t tls_allocation = mem.map_dynamic(0x1000ULL, 0x1000ULL, 3, 0);\n";
    cpp << "    if (!tls_allocation) { logger.log(ps4::runtime::LogLevel::Error, \"Memory\", \"Falha ao alocar o bloco TLS guest\"); logger.wait_for_enter_on_exit(); return 1; }\n";
    cpp << "    ctx.fs_base = tls_allocation + 0x800ULL;\n";
    cpp << "    mem.write64(ctx.fs_base, ctx.fs_base);\n";
    cpp << "    apply_relocations(mem);\n";
    cpp << "    logger.log(ps4::runtime::LogLevel::Info, \"Loader\", \"Relocações aplicadas\");\n";
    cpp << "    ctx.rsp() = " << (image_end + runtime_reserve - runtime_stack_headroom) << "ULL;\n";
    cpp << "    const uint64_t args = ctx.rsp() + 256;\n";
    cpp << "    const uint64_t name = args + 32;\n";
    cpp << "    mem.write64(args, 1);\n";
    cpp << "    mem.write64(args + 8, name);\n";
    cpp << "    mem.write64(args + 16, 0);\n";
    cpp << "    mem.write64(args + 24, 0);\n";
    cpp << "    static constexpr char program[] = \"game\";\n";
    cpp << "    mem.write_bytes(name, program, sizeof(program));\n";
    cpp << "    ctx.rdi() = args;\n";
    if (!entry_fn.empty()) {
        cpp << "    logger.log(ps4::runtime::LogLevel::Info, \"Boot\", \"Entrando no ponto de entrada recompilado\");\n";
        cpp << "    try {\n";
        for (const auto& name : startup_fns) {
            cpp << "        { const auto entry_ctx = ctx; ctx = ps4::runtime::CpuContext{}; ctx.rsp() = entry_ctx.regs[4]; ctx.fs_base = entry_ctx.fs_base;\n";
            cpp << "          mem.push64(ctx, 0); " << name << "(ctx, mem); (void)mem.pop64(ctx); ctx = entry_ctx; }\n";
        }
        cpp << "        " << entry_fn << "(ctx, mem);\n    }\n";
        cpp << "    catch (const ps4::runtime::orbis::GuestProcessExit& e) { ctx.rax() = static_cast<uint64_t>(static_cast<int64_t>(e.code)); }\n";
        cpp << "    catch (const std::exception& e) { logger.log(ps4::runtime::LogLevel::Error, \"Runtime\", e.what()); logger.wait_for_enter_on_exit(); return 1; }\n";
    }
    cpp << "    ps4::runtime::SyncManager::instance().join_all_threads();\n";
    cpp << "    std::ostringstream shutdown_detail;\n";
    cpp << "    const auto& video = ps4::runtime::gpu::VideoOutDevice::instance();\n";
    cpp << "    const auto& video_stats = video.stats();\n";
    cpp << "    shutdown_detail << \"Process exited with RAX=\" << ctx.rax() << \" guest_pc=0x\" << std::hex << ps4::runtime::MemorySpace::current_guest_pc()\n";
    cpp << "                    << \" window=\" << video.window_active() << \" submits=\" << video_stats.submitted_buffers\n";
    cpp << "                    << \" packets=\" << video_stats.parsed_packets << \" draws=\" << video_stats.draw_calls\n";
    cpp << "                    << \" flips=\" << video_stats.flips;\n";
    cpp << "    logger.log(ps4::runtime::LogLevel::Info, \"Shutdown\", shutdown_detail.str());\n";
    cpp << "    logger.wait_for_enter_on_exit();\n";
    cpp << "    return static_cast<int>(ctx.rax());\n";
    cpp << "}\n";

    std::ofstream cm(fs::path(output_dir) / "CMakeLists.txt");
    if (!cm) {
        throw std::runtime_error("Failed to create output CMakeLists.txt");
    }
    const std::string root_path = opts.recomp_root.empty()
        ? "${CMAKE_CURRENT_LIST_DIR}"
        : fs::path(opts.recomp_root).generic_string();
    cm << "cmake_minimum_required(VERSION 3.20)\n";
    cm << "project(" << opts.project_name << " LANGUAGES CXX)\n";
    cm << "set(CMAKE_CXX_STANDARD 20)\n";
    cm << "set(PS4RECOMP_ROOT \"" << root_path << "\" CACHE PATH \"Path to PS4 Recomp root\")\n";
    cm << "add_executable(" << opts.project_name << "\n";
    cm << "    recompiled_main.cpp\n";
    for (size_t part = 0; part < part_count; ++part) {
        cm << "    recompiled_part_" << part << ".cpp\n";
    }
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/cpu_context.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/gcn_shader.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/spirv_emitter.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/pm4_parser.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/graphics_command_bridge.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/gpu_backend.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/audio_backend.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/pad_backend.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/heap_allocator.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/logger.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/sync_manager.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/vfs_device.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/module_manager.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/runtime/orbis_hle.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/vfs/pak_crypto.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/vfs/pak_archive.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/vfs/pak_writer.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/vfs/decompression_manager.cpp\"\n";
    cm << "    \"${PS4RECOMP_ROOT}/src/vfs/hashed_package.cpp\"\n";
    cm << ")\n";
    cm << "target_include_directories(" << opts.project_name << " PRIVATE \"${PS4RECOMP_ROOT}/include\")\n";
}

} // namespace ps4::emitter
