# Meta 146 — HLE de `operator delete` alinhado

## Objetivo
Resolver o NID `bZx+FFSlkUM` (`_ZdlPvSt11align_val_t`) para o HLE de liberação de memória já existente.

## Escopo
1. Mapear a variante C++20 de delete alinhado ao stub `free` do HeapAllocator.
2. Validar a resolução e a liberação de um bloco alocado.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
