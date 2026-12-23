# Meta 150 — Diagnóstico de `std::_Xbad_alloc`

## Objetivo
Resolver `_ZSt11_Xbad_allocv` (NID `eT2UsmTewbU`) com diagnóstico explícito de falha de alocação C++.

## Escopo
1. Registrar o NID e emitir diagnóstico controlado sem lançar exceção do runtime host.
2. Testar resolução e retorno de erro.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
