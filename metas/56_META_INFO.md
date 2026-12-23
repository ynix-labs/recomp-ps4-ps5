# Meta 56 — Embaralhamento Vetorial SSE/SSE2 (`shufps` e `pshufd`)

## Objetivo
Implementar a decodificação e emissão C++ para instruções de permutação de lanes 32-bit em registradores `xmm` (`0F C6 /r ib` `shufps` e `66 0F 70 /r ib` `pshufd`), muito frequentes em multiplicação de matrizes 4x4, produto escalar e preenchimento (*splat*) de constantes vetoriais.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `ShufpsXmmImm` e `PshufdXmmImm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0xC6` (sem `66`/`F2`/`F3`) e `66 0F 70` com `mod == 3` e imediato `imm8`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir permutação dos 4 elementos `.u32[0..3]` conforme os bits `[1:0]`, `[3:2]`, `[5:4]`, `[7:6]` de `imm8`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `shufps` e `pshufd`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
