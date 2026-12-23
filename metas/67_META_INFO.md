# Meta 67 — Extensão de Sinal em `RAX` (`cbw`/`cwde`/`cdqe` `0x98`) e Aritmética com Carry/Borrow (`adc`/`sbb`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções `cbw`/`cwde`/`cdqe` (`0x98`) e aritmética com carry/borrow (`adc r/m, r` `0x11`, `sbb r/m, r` `0x19`, `adc r/m, imm8/32` `0x83 /2` / `0x81 /2`, `sbb r/m, imm8/32` `0x83 /3` / `0x81 /3`), essenciais para aritmética multi-precisão, ponteiros e rotinas matemáticas compiladas pelo Clang/LLVM.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `CbwCwdeCdqe`, `AdcRegReg`, `SbbRegReg`, `AdcRegImm32`, `SbbRegImm32`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x98` (com prefixos `0x66` e `REX.W`).
   - Decodificar `0x11` (`adc`), `0x19` (`sbb`), além de `0x81 /2 /3` e `0x83 /2 /3`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir `cbw`/`cwde`/`cdqe` preservando ou zerando os bits superiores conforme a largura.
   - Emitir `adc`/`sbb` utilizando e atualizando `ctx.cf`, `ctx.zf` e `ctx.sf`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar todas as variantes via `ctest`.
