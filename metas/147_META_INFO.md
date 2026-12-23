# Meta 147 — Diagnóstico HLE `__cxa_pure_virtual`

## Objetivo
Resolver `__cxa_pure_virtual` (NID `zr094EQ39Ww`) com um HLE de falha explícita, evitando uma chamada importada sem diagnóstico.

## Escopo
1. Registrar o NID C++ runtime e emitir diagnóstico claro indicando chamada virtual pura.
2. Cobrir a resolução e a reação controlada do stub em teste.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
