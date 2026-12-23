# Meta 152 — Diagnóstico de retenção de exceção C++

## Objetivo
Mapear `__cxa_increment_exception_refcount` (NID `PsrRUg671K0`) para um stub explícito que registre a limitação do runtime atual e retorne sem corromper o host.

## Escopo
1. Registrar NID e diagnosticar operação de referência de exceção não suportada.
2. Testar resolução e retorno controlado para ponteiro nulo e não nulo.
3. Rodar build, `ctest` e medir NIDs do binário PS5.
