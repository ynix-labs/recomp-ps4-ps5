# Meta 136 — HLE C++ `uncaught_exception`

## Objetivo
Implementar e resolver `_ZSt18uncaught_exceptionv` (`Q1BL70XVV0o`) com o estado de exceções C++ do processo host.

## Escopo
1. Retornar verdadeiro enquanto há exceção C++ em propagação e falso fora do unwinding.
2. Mapear o NID e testar o estado normal.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
