# Meta 17 — Info: Tabela de Saltos (*Jump Tables*) & Blocos Básicos no Lifter

> Índice: [Metas](README.md) | Status: [17_META_STATUS](17_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Aprimorar o `X86Lifter` para analisar grafos de fluxo de controle (*CFG*) dentro de funções com múltiplos blocos básicos, detectar *jump tables* (`switch/case` compilados em `.rodata`) e evitar cortes prematuros em `ret` intermediários quando existem desvios condicionais para blocos posteriores.

## Escopo Planejado
- Tipo `BasicBlock` em `include/lifter/types/basic_block.hpp` seguindo o padrão `types/`.
- Descoberta de blocos básicos por BFS/DFS intra-função no `X86Lifter` (não parando no primeiro `ret` se houver ramos alcançáveis à frente).
- Testes unitários no `recomp_tests` com função contendo múltiplos retornos e ramificação condicional.
