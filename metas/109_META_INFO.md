# Meta 109 — `memalign` / `reallocalign` para Imports PS5

## Objetivo
Dar HLE às funções de alocação alinhada importadas pelo ELF PS5, `memalign` (`Ujf3KzMvRmI`) e `reallocalign` (`OGybVuPAhAY`), identificadas pelo mapa fixado na Meta 108.

## Escopo
1. Alocar com alinhamento validado e preservar conteúdo em `reallocalign`.
2. Registrar os NIDs com HLE compatível.
3. Testar alinhamento/cópia e medir NIDs PS5 resolvidos.
