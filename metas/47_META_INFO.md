# Meta 47 — Instruções de Bit Scan x86-64 (`bsf`, `bsr`, `bt`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para operações de busca e teste de bits (`0x0F 0xBC` `bsf`, `0x0F 0xBD` `bsr`, `0x0F 0xA3` `bt r, r`), amplamente utilizadas em alocadores, bitmasks de física/colisão e loops de eventos em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `BsfRegReg`, `BsrRegReg` e `BtRegReg`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0xBC` (`bsf`), `0x0F 0xBD` (`bsr`) e `0x0F 0xA3` (`bt`) com `mod == 3` e `rex_w`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir usando `std::countr_zero` / `std::countl_zero` (`<bit>` C++20) para `bsf`/`bsr` (atualizando `ctx.zf`) e deslocamento para `bt` (atualizando `ctx.cf`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `bsf`, `bsr` e `bt`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
