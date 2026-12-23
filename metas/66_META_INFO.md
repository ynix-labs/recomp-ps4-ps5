# Meta 66 — Multiplicação `mul` / `imul` 128-bit (`0xF7 /4 /5`) e Deslocamentos Duplos (`shld` / `shrd`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções de multiplicação sem sinal/com sinal de largura dupla (`mul r/m32`, `mul r/m64`, `imul r/m32`, `imul r/m64` via opcode `0xF7 /4 /5`) gravando em `EDX:EAX` / `RDX:RAX`, além de deslocamentos duplos (`shld` `0x0F 0xA4 / 0x0F 0xA5` e `shrd` `0x0F 0xAC / 0x0F 0xAD`).

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `MulReg`, `Imul1Reg`, `ShldRegImm`, `ShldRegCl`, `ShrdRegImm`, `ShrdRegCl`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0xF7 /4` (`mul`) e `0xF7 /5` (`imul` operando único).
   - Decodificar `0x0F 0xA4` (`shld r/m, r, imm8`), `0x0F 0xA5` (`shld r/m, r, cl`), `0x0F 0xAC` (`shrd r/m, r, imm8`), `0x0F 0xAD` (`shrd r/m, r, cl`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir multiplicação 64-bit (`__uint128_t` / `__int128_t`) e 32-bit (`uint64_t` / `int64_t`) gravando parte baixa em `RAX` e parte alta em `RDX`.
   - Emitir deslocamentos duplos `shld` e `shrd` em 32-bit e 64-bit.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `mul`, `imul` 128-bit, `shld` e `shrd` no `ctest`.
