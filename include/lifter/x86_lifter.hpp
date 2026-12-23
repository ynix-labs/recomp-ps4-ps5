#pragma once

#include "loader/binary_loader.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ps4::lifter {

enum class OpKind {
    Unknown,
    Nop,
    Ret,
    PushReg,
    PopReg,
    MovRegReg,
    MovRegImm64,
    MovRegImm32,
    MovRegMemDisp,   // dst_reg = *(src_reg + imm)
    MovMemDispReg,   // *(dst_reg + imm) = src_reg
    LeaRegRipRel,    // dst_reg = target_addr (RIP + disp32)
    AddRegImm32,
    AddRegReg,
    SubRegImm32,
    SubRegReg,
    XorRegReg,
    CmpRegImm32,
    CmpRegReg,
    TestRegReg,
    JmpRel,
    JeRel,
    JneRel,
    JlRel,
    JgeRel,
    JleRel,
    JgRel,
    CallRel32,
    JmpReg,
    CallReg,
    MovapsRegReg,
    XorpsRegReg,
    PxorRegReg,
    MovssRegReg,
    AddssRegReg,
    SubssRegReg,
    MulssRegReg,
    DivssRegReg,
    MovsdRegReg,
    AddsdRegReg,
    Syscall,
    Int3
};

struct DecodedInsn {
    uint64_t address = 0;
    uint8_t  length = 0;
    OpKind   kind = OpKind::Unknown;
    uint8_t  dst_reg = 0;
    uint8_t  src_reg = 0;
    int64_t  imm = 0;
    uint64_t target_addr = 0;
    std::string raw_mnemonic;
};

struct LiftedFunction {
    std::string name;
    uint64_t start_addr = 0;
    std::vector<DecodedInsn> insns;
};

class X86Lifter {
public:
    static std::string reg_name(uint8_t reg_idx);

    static DecodedInsn decode_one(const uint8_t* code, size_t max_len, uint64_t rip);

    static LiftedFunction lift_function(const std::string& name,
                                        const uint8_t* code,
                                        size_t max_len,
                                        uint64_t start_addr,
                                        size_t max_insns = 512);

    /// Discovers and lifts entry_point plus all reachable internal CallRel32 functions.
    static std::vector<LiftedFunction> lift_program(const loader::Ps4Binary& bin);
};

} // namespace ps4::lifter
