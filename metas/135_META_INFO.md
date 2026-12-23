# Meta 135 — HLEs atômicos compare-exchange de 32 bits

## Objetivo
Implementar e resolver `_Atomic_compare_exchange_strong_4` (`s+LfDF7LKxM`) e `_Atomic_compare_exchange_weak_4` (`0AgCOypbQ90`).

## Escopo
1. Comparar memória guest ao valor esperado, trocar pelo valor desejado em igualdade e atualizar o esperado em falha.
2. Mapear NIDs e testar sucesso e falha.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
