# Meta 124 — HLEs `strcasecmp` / `strncasecmp`

## Objetivo
Implementar e resolver comparação de strings sem distinção ASCII entre maiúsculas/minúsculas: `strcasecmp` (`AV6ipCNa4Rw`) e `strncasecmp` (`pXvbDfchu6k`).

## Escopo
1. Comparar bytes ASCII sem sinal, com limite opcional em `strncasecmp`.
2. Mapear NIDs e testar igualdade ignorando caixa, diferença e limite.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
