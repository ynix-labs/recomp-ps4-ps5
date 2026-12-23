# Meta 53 — Carga/Armazenamento SSE/SSE2 em Memória (`movss`/`movsd` `[base + disp]`)

## Objetivo
Implementar a decodificação e emissão C++ para carregamento e armazenamento de valores `float`/`double` entre registradores `xmm` e memória (`F3 0F 10`/`11` `movss xmm, [base+disp]` / `movss [base+disp], xmm` e `F2 0F 10`/`11` `movsd`), essenciais para leitura de vetores, matrizes, posições e constantes em memória nos jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `MovssXmmMem`, `MovssMemXmm`, `MovsdXmmMem`, `MovsdMemXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `F3`/`F2` + `0x0F` + `0x10`/`0x11` com `mod = 0/1/2` (`[base + disp]`, incluindo `[rsp + disp]`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir `mem.read_bytes(addr, &ctx.xmm[...].u32[0], 4)` / `mem.write_bytes(addr, ...)` (e `8` bytes para `movsd`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `movss` e `movsd` com `[base + disp]`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
