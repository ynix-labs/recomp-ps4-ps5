# Meta 162 — HLE `strspn`

## Objetivo
Resolver `strspn` (NID `-kU6bB4M-+k`) contando o prefixo guest composto apenas por caracteres do conjunto aceito.

## Escopo
1. Ler as duas C strings guest com limite e retornar tamanho do prefixo.
2. Testar conjunto com múltiplos caracteres e prefixo vazio.
3. Build, `ctest` e cobertura PS5.
