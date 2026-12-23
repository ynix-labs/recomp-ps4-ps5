# Meta 134 — HLE libc `time`

## Objetivo
Implementar e resolver `time` (`wLlFkwG9UcQ`) retornando segundos desde Unix epoch e escrevendo-os no ponteiro guest opcional.

## Escopo
1. Usar relógio do sistema e preservar semântica do ponteiro nulo/opcional da ABI guest.
2. Mapear o NID e testar retorno e escrita de `time_t` guest.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
