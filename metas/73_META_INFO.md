# Meta 73 — Deslocamentos e Rotações em Memória `[base+disp]` (`0xC1`, `0xD1`, `0xD3`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções de deslocamento e rotação (`shl`, `shr`, `sar`, `rol`, `ror`) operando diretamente sobre memória `[base+disp]` com imediato (`0xC1`), `1` (`0xD1`) ou `CL` (`0xD3`), em 32-bit e 64-bit.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `ShiftMemImm` e `ShiftMemCl` (codificando subop `/0`, `/1`, `/4`, `/5`, `/7` em `scale` para manter o código compacto e uniforme).
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender Group 2 (`0xC1`, `0xD1`, `0xD3`) para operandos `[base+disp]`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura-modificação-escrita tipada (`uint32_t`/`uint64_t`) para `ShiftMemImm` e `ShiftMemCl`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `shl`, `shr`, `sar`, `rol` e `ror` sobre memória via `ctest`.
