# Meta 10 — Info: Decodificação x86-64 Avançada (`imul`, Shifts, Bitwise & SIB)

> Índice: [Metas](README.md) | Status: [10_META_STATUS](10_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Ampliar o `X86Lifter` e o `CppEmitter` com instruções aritméticas/bit-a-bit essenciais usadas por código compilado em C/C++ de jogos do PS4 (`imul`, `shl`, `shr`, `sar`, `and`, `or`, além de modos de endereçamento SIB com escala).

## Escopo Planejado
- Novos `OpKind` em `include/lifter/types/op_kind.hpp`.
- Decodificação de `imul` (`0x0F 0xAF`, `0x69`, `0x6B`), shifts (`0xC1 /4 /5 /7`) e `and`/`or` (`0x21`, `0x09`, `0x81 /1 /4`, `0x83 /1 /4`).
- Emissão C++20 correspondente e testes unitários em `recomp_tests`.
