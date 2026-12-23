# Meta 48 — Instruções `bswap` e Contagem de Bits (`popcnt`, `lzcnt`, `tzcnt`)

## Objetivo
Implementar a decodificação e emissão C++20 para inversão de *endianness* (`0x0F 0xC8..0xCF` `bswap r32/r64`, fundamental para leitura de cabeçalhos de rede e arquivos big-endian) e instruções de contagem de bits (`F3 0F B8` `popcnt`, `F3 0F BD` `lzcnt`, `F3 0F BC` `tzcnt`).

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `BswapReg`, `PopcntRegReg`, `LzcntRegReg`, `TzcntRegReg`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0xC8..0xCF` (`bswap`) e prefixo `0xF3` + `0x0F` `0xB8`/`0xBC`/`0xBD` (`popcnt`, `tzcnt`, `lzcnt`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir usando `std::byteswap` / máscara de bytes, `std::popcount`, `std::countl_zero` e `std::countr_zero` (`<bit>` C++20).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `bswap`, `popcnt`, `lzcnt` e `tzcnt`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
