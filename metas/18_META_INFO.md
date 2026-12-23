# Meta 18 — Info: Resolução de *Jump Tables* & Dados `.rodata` no Lifter

> Índice: [Metas](README.md) | Status: [18_META_STATUS](18_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Permitir que o `X86Lifter` resolva *jump tables* (`switch/case`) armazenadas em segmentos de leitura (`.rodata`) e gere um `switch` ou tabela de `goto` no `CppEmitter` quando encontrar desvios indiretos baseados em tabela.

## Escopo Planejado
- Tipo `JumpTableInfo` em `include/lifter/types/jump_table_info.hpp`.
- Leitura de entradas de *jump table* a partir de `Ps4Binary::read_vaddr` durante `lift_program`.
- Emissão de despacho por tabela no `CppEmitter` e testes unitários no `recomp_tests`.
