# Meta 75 — Comparações e Conversões SSE2 (`ucomiss`/`ucomisd`, `cvtsi2ss`/`cvtsi2sd`, `sqrtss`/`sqrtsd`) com Memória `[base+disp]` no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções escalares SSE/SSE2 `ucomiss` / `ucomisd` (`0x0F 0x2E`), `cvtsi2ss` / `cvtsi2sd` (`0xF3`/`0xF2 0x0F 0x2A`) e `sqrtss` / `sqrtsd` (`0xF3`/`0xF2 0x0F 0x51`) operando sobre `[base+disp]` em memória.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `UcomiMem`, `Cvtsi2fpMem`, `SqrtScalarMem`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender o bloco SSE/SSE2 de memória para `0x2E`, `0x2A` e `0x51`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura tipada (`float`/`double`/`int32_t`/`int64_t`) de memória com atualização de `ctx.zf`, `ctx.cf` (`ucomis*`) e `ctx.xmm[dst]`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `ucomiss`, `ucomisd`, `cvtsi2ss`, `cvtsi2sd`, `sqrtss`, `sqrtsd` com `[base+disp]` via `ctest`.
