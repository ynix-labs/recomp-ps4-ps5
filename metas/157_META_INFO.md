# Meta 157 — Diagnóstico `std::bad_function_call`

## Objetivo
Resolver `_ZSt19_Xbad_function_callv` (NID `MELi-cKqWq0`) com diagnóstico explícito de invocação de `std::function` vazia.

## Escopo
1. Registrar o NID observado no binário PS5.
2. Registrar a chamada inválida e retornar estado de erro controlado ao guest.
3. Testar resolver/stub, build, `ctest` e cobertura PS5.
