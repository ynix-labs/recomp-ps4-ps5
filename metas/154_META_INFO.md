# Meta 154 — Diagnóstico C++ `_Xout_of_range`

## Objetivo
Resolver `_ZSt14_Xout_of_rangePKc` (NID `ozMAr28BwSY`) com diagnóstico guest explícito da mensagem e retorno controlado.

## Escopo
1. Registrar NID e ler a mensagem C string guest com limite.
2. Testar resolução, mensagem válida e ponteiro nulo.
3. Rodar build, `ctest` e medir NIDs PS5.
