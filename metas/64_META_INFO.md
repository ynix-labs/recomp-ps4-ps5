# Meta 64 — Rotação de Bits (`rol`, `ror`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++20 para rotação de bits à esquerda e à direita (`0xC1 /0` `rol r, imm8` e `0xC1 /1` `ror r, imm8`, além de `0xD1 /0 /1` rotação por 1), utilizadas em funções de hash (SHA, CRC, xxHash), criptografia e geração de números pseudoaleatórios em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `RolRegImm` e `RorRegImm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Estender Group 2 (`0xC1` / `0xD1`) para `subop == 0` (`rol`) e `subop == 1` (`ror`) com `rex_w`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir usando `std::rotl` e `std::rotr` (`<bit>` C++20) respeitando largura 32/64 bits.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `rol` e `ror` (32 e 64 bits).

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
