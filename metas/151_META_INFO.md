# Meta 151 — Diagnóstico C++ `_Xlength_error`

## Objetivo
Resolver `_ZSt14_Xlength_errorPKc` (NID `tQIo+GIPklo`) com diagnóstico de erro de comprimento guest.

## Escopo
1. Registrar o NID e reportar o texto guest da exceção sem lançá-la no processo host.
2. Testar resolução e retorno de erro.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
