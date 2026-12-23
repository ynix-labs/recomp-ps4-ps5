# Meta 95 — Distribuição das Extensões ModRM Desconhecidas para `0xFF`

## Objetivo
Identificar qual extensão `/0` a `/7` do opcode `0xFF` causa as ocorrências restantes no topo do histograma de desconhecidas do binário PS5.

## Escopo
1. Acrescentar ao `--coverage` contagens das extensões ModRM de instruções desconhecidas iniciadas por `0xFF`.
2. Exibir essas contagens sem alterar as métricas existentes.
3. Testar a contagem com um binário sintético e medir `PPSA21703/eboot.bin` para definir a Meta 96.
