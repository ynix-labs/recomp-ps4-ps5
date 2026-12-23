# Meta 98 — Prefixos de Segmento Ignorados em Modo 64-bit

## Objetivo
Consumir prefixos de segmento `CS`/`SS`/`DS`/`ES` (`2E`, `36`, `3E`, `26`), ignorados em endereçamento normal de modo x86-64, antes de decodificar a instrução seguinte.

## Escopo
1. Aceitar esses bytes no loop de prefixos legado sem alterar o tratamento de `FS`/`GS` (`64`/`65`).
2. Garantir o comprimento correto de instruções com prefixos `66` e segmento combinado.
3. Testar instruções `NOP` e SSE2 com prefixo combinado, rodar `ctest` e medir cobertura PS5.
