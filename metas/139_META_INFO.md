# Meta 139 — HLE `__atomic_compare_exchange_4`

## Objetivo
Implementar e resolver `__atomic_compare_exchange_4` (`lku-VgKK0RE`) com ABI GCC e comparação guest atômica de 32 bits.

## Escopo
1. Comparar expected/actual, gravar desired em igualdade e atualizar expected em falha.
2. Mapear NID e testar sucesso e falha.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
