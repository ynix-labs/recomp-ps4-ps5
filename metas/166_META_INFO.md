# Meta 166 — Tabela guest `_Getptoupper`

## Objetivo
Resolver `_Getptoupper` (NID `rcQCUr0EaRU`) com tabela guest estável que mapeia bytes ASCII para uppercase.

## Escopo
1. Materializar 257 entradas `uint16_t`, slot EOF e valores 0–255.
2. Testar `a`→`A`, identidade de dígito e slot EOF.
3. Build, `ctest` e cobertura NIDs PS5.
