# Meta 132 — HLE `modf` com saída guest

## Objetivo
Implementar e resolver `modf` (`0WMHDb5Dt94`), separando parte integral para memória guest e retornando a parte fracionária em XMM0.

## Escopo
1. Respeitar sinal, integral/fração e argumentos segundo ABI System V AMD64.
2. Mapear o NID e testar positivos, negativos e valores inteiros.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
