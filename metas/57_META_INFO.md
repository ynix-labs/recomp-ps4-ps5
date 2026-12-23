# Meta 57 — Mínimo e Máximo SSE/SSE2 (`minss`, `maxss`, `minsd`, `maxsd`, `minps`, `maxps`)

## Objetivo
Implementar a decodificação e emissão C++ para instruções de mínimo e máximo escalar e vetorial (`0x0F 0x5D` `minss`/`minsd`/`minps` e `0x0F 0x5F` `maxss`/`maxsd`/`maxps`), amplamente utilizadas em *clamping* de física, câmera, HUD e animação em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `MinssXmmXmm`, `MaxssXmmXmm`, `MinsdXmmXmm`, `MaxsdXmmXmm`, `MinpsXmmXmm`, `MaxpsXmmXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x5D` e `0x0F 0x5F` com `pfx_f3` (escalar float), `pfx_f2` (escalar double) e sem prefixo (vetorial 4xf32).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir comparações `a < b ? a : b` (`min`) e `a > b ? a : b` (`max`) preservando a semântica SSE para `NaN` / `-0.0` (retornando o segundo operando `src` quando a comparação for falsa).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `minss`, `maxss`, `minsd`, `maxsd`, `minps` e `maxps`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
