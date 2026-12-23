# Meta 152 — Diagnóstico de retenção de exceção C++

## Objetivo
Implementar `__cxa_increment_exception_refcount` (NID `PsrRUg671K0`) incrementando atomicamente `referenceCount` no cabeçalho de exceção libc++abi guest para um objeto não nulo.

## Escopo
1. Registrar NID e incrementar o contador no layout x86-64 de `__cxa_exception`; ponteiro nulo é no-op.
2. Testar o incremento real em memória guest, ponteiro nulo e resolução.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
