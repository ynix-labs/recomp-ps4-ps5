# Meta 165 — Tabela guest `_Getptolower`

## Objetivo
Resolver `_Getptolower` (NID `1uJgoVq3bQU`) com tabela guest estável que mapeia bytes ASCII para lowercase.

## Escopo
1. Materializar 257 entradas `uint16_t`, com slot EOF seguido pelos valores 0–255.
2. Testar mapeamento `A`→`a`, identidade de dígito e slot EOF.
3. Build, `ctest` e medição NIDs PS5.
