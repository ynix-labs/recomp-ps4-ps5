# Meta 149 — Diagnóstico C++ `std::terminate`

## Objetivo
Resolver `_ZSt9terminatev` (NID `qYhnoevd9bI`) com diagnóstico explícito e retorno controlado, sem encerrar o processo host.

## Escopo
1. Registrar o NID e emitir mensagem de término anormal do runtime guest.
2. Testar a resolução e o retorno controlado do stub.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
