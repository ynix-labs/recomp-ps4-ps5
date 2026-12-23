# Meta 115 — HLE `strncpy` / `strnlen`

## Objetivo
Implementar `strncpy` (`6sJWiWSRuqk`) e `strnlen` (`5jNubw4vlAA`), dois imports de string do runtime C ainda sem HLE no ELF PS5.

## Escopo
1. Respeitar limites `n`, padding NUL de `strncpy` e retorno/limite de `strnlen`.
2. Mapear os NIDs e testar truncamento, padding e comprimento limitado.
3. Rodar build completo, `ctest` e medir NIDs resolvidos no PS5.
