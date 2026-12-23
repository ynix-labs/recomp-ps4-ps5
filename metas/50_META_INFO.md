# Meta 50 — Comparação Escalar SSE/SSE2 (`ucomiss`, `ucomisd`, `comiss`, `comisd`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para comparações escalares de ponto flutuante (`0x0F 0x2E` `ucomiss` / `0x66 0x0F 0x2E` `ucomisd`, `0x0F 0x2F` `comiss` / `0x66 0x0F 0x2F` `comisd`), atualizando `ctx.zf` e `ctx.cf` para ramificações `ja`/`jb`/`je`/`jne` usadas em física, câmera e colisões em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `UcomissXmmXmm` e `UcomisdXmmXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x2E`/`0x2F` (sem `0x66` -> `float` 32-bit; com `0x66` -> `double` 64-bit) com `mod == 3`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Comparar `a` e `b` (`f32[0]` ou `f64[0]`): se `std::isnan(a) || std::isnan(b)` -> `zf=true; cf=true;`; senão `zf = (a == b); cf = (a < b); sf = false;`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `ucomiss`, `ucomisd`, `comiss` e `comisd`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
