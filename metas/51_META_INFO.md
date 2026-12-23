# Meta 51 — Aritmética Double SSE2 (`subsd`, `mulsd`, `divsd`) e Transferência `movd`/`movq`

## Objetivo
Implementar a decodificação e emissão C++ para operações aritméticas escalares em precisão dupla (`F2 0F 5C` `subsd`, `F2 0F 59` `mulsd`, `F2 0F 5E` `divsd`) e transferência direta entre registradores inteiros e SIMD (`66 0F 6E` `movd`/`movq xmm, r`, `66 0F 7E` `movd`/`movq r, xmm`).

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `SubsdRegReg`, `MulsdRegReg`, `DivsdRegReg`, `MovqXmmReg` e `MovqRegXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `F2 0F 5C/59/5E` e `66 0F 6E/7E` com `mod == 3` e `rex_w`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir operações `.f64[0]` e transferência de bits `.u64[0]` / `.u32[0]` entre `ctx.xmm` e `ctx.regs`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `subsd`, `mulsd`, `divsd`, `movq` e `movd`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
