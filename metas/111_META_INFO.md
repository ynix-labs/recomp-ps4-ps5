# Meta 111 — HLE `atan2` / `atan2f` e Resolução de NIDs

## Objetivo
Adicionar HLE às imports `atan2f` (`EH-x713A99c`) e `atan2` (`HUbZmOnT-Dg`) observadas no ELF PS5, usando argumentos e resultados nos registradores XMM conforme ABI x86-64.

## Escopo
1. Implementar as variantes float/double sem alterar estado não relacionado.
2. Registrar os NIDs verificados no snapshot da Meta 108.
3. Testar resultados e resolução, rodar `ctest` e medir NIDs PS5.
