# Meta 148 — HLE de exceção primária C++

## Objetivo
Resolver `__cxa_rethrow_primary_exception` (NID `qKQiNX91IGo`) com diagnóstico controlado de rethrow indisponível no runtime guest atual.

## Escopo
1. Registrar o NID e tratar o argumento de exceção nulo e não nulo sem derrubar o host.
2. Testar resolução e retorno/diagnóstico.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
