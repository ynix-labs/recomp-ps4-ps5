# Meta 122 — HLE `qsort_s` com contexto guest

## Objetivo
Implementar e resolver `qsort_s` (`G7yOZJObV+4`), variante de ordenação cujo comparador recebe um contexto adicional.

## Escopo
1. Despachar o comparador guest com argumentos `(contexto, elemento A, elemento B)` conforme ABI da função.
2. Mapear o NID e testar ordenação com contexto e array vazio.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
