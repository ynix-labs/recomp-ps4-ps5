# Meta 65 — Deslocamentos e Rotações Variáveis por `CL` (`0xD3`: `shl`/`shr`/`sar`/`rol`/`ror r, cl`)

## Objetivo
Implementar a decodificação e emissão C++20 para deslocamentos e rotações com contagem dinâmica em `CL` (`0xD3 /0` `rol`, `/1` `ror`, `/4` `shl`, `/5` `shr`, `/7` `sar`), muito comuns em tabelas de bits, decodificação de streams e hashes.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `ShlRegCl`, `ShrRegCl`, `SarRegCl`, `RolRegCl`, `RorRegCl`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Estender Group 2 para `op == 0xD3` (`mod == 3`) com `rex_w`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir máscara `(ctx.rcx() & (is_64bit ? 63u : 31u))` com `<<`, `>>`, `std::rotl` e `std::rotr`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar `shl rax, cl`, `shr ecx, cl`, `sar rdx, cl` e `rol rbx, cl`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
