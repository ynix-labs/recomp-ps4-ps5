# Meta 74 — Operações SSE2 Escalares (`addss`/`subss`/`mulss`/`divss` e `addsd`/`subsd`/`mulsd`/`divsd`) com Memória `[base+disp]` no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das operações aritméticas escalares SSE/SSE2 (`addss`/`subss`/`mulss`/`divss` `0xF3 0x0F 0x58/0x5C/0x59/0x5E` e `addsd`/`subsd`/`mulsd`/`divsd` `0xF2 0x0F 0x58/0x5C/0x59/0x5E`) quando o operando fonte é uma posição de memória `[base+disp]`, extremamente comuns em física, câmera e renderização 2D/3D.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `ScalarFloatMem` (codificando `op2` em `scale` e `is_64bit = true` para `double`/`sd` vs `false` para `float`/`ss`).
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender o bloco SSE/SSE2 (`0x58`, `0x59`, `0x5C`, `0x5E` com `pfx_f3`/`pfx_f2`) para operandos de memória `[base+disp]` (incluindo SIB `[rsp+disp]`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura de `float`/`double` de memória e operação direta em `ctx.xmm[dst].f32[0]` / `.f64[0]`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `addss`, `mulss`, `subsd`, `divsd` com `[base+disp]` via `ctest`.
