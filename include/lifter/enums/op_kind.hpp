#pragma once

namespace ps4::lifter {

/// Categorias de instruções x86-64 suportadas pelo lifter.
enum class OpKind {
    Unknown,
    Nop,
    Ret,
    PushReg,
    PopReg,
    MovRegReg,
    CmovccRegReg,
    SetccReg,
    MovzxRegReg,
    MovsxRegReg,
    MovRegImm64,
    MovRegImm32,
    MovRegMemDisp,   // dst_reg = *(src_reg + imm)
    MovMemDispReg,   // *(dst_reg + imm) = src_reg
    MovRegMemSib,    // dst_reg = *(src_reg + index_reg*scale + imm)
    MovMemSibReg,    // *(dst_reg + index_reg*scale + imm) = src_reg
    LeaRegRipRel,    // dst_reg = target_addr (RIP + disp32)
    LeaRegBaseDisp,  // dst_reg = src_reg + imm (ex.: [rsp+disp])
    LeaRegSib,       // dst_reg = src_reg + index_reg*scale + imm
    AddRegImm32,
    AddRegReg,
    SubRegImm32,
    SubRegReg,
    ImulRegReg,
    ImulRegRegImm,
    AndRegReg,
    AndRegImm32,
    OrRegReg,
    OrRegImm32,
    ShlRegImm,
    ShrRegImm,
    SarRegImm,
    XorRegReg,
    NegReg,
    NotReg,
    IncReg,
    DecReg,
    CdqCqo,
    DivReg,
    IdivReg,
    BsfRegReg,
    BsrRegReg,
    BtRegReg,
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
    JbRel,
    JaeRel,
    JbeRel,
    JaRel,
    CallRel32,
    CallRipRelMem,
    JmpReg,
    JmpRipRelMem,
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
    Cvtsi2ssXmmReg,
    Cvtsi2sdXmmReg,
    Cvttss2siRegXmm,
    Cvttsd2siRegXmm,
    RepMovs,
    RepStos,
    Syscall,
    Int3
};

} // namespace ps4::lifter
