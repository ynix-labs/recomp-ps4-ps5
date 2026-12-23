# Meta 54 — Carga/Armazenamento Vetorial 128-bit (`movaps`, `movups`, `movdqa`, `movdqu`)

## Objetivo
Implementar a decodificação e emissão C++ para leitura e escrita de registradores `xmm` completos (16 bytes) em memória (`0F 28/29` `movaps`, `0F 10/11` `movups`, `66 0F 6F/7F` `movdqa`, `F3 0F 6F/7F` `movdqu`), amplamente usados em *memcpy* vetorizado, cópia de matrizes 4x4 e manipulação de vértices/sprites no PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `MovXmm128Mem` e `MovMemXmm128`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0F 28/29`, `0F 10/11` (sem `F2`/`F3`), `66 0F 6F/7F` e `F3 0F 6F/7F` com `mod = 0/1/2`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir `mem.read_bytes(..., &ctx.xmm[...], 16)` e `mem.write_bytes(..., &ctx.xmm[...], 16)`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `movaps`, `movups`, `movdqa` e `movdqu` com memória.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
