# Meta 104 — Extensões ModRM Desconhecidas em `REX.W + 0x83`

## Objetivo
Descobrir quais extensões `/0`–`/7` do ModRM aparecem no opcode `0x83` depois de `REX.W` entre as instruções desconhecidas do ELF PS5.

## Escopo
1. Contabilizar e exibir a distribuição das extensões ModRM dos desconhecidos `48 83`.
2. Testar o histograma com um caso controlado.
3. Rodar `ctest` e medir `PPSA21703/eboot.bin` para escolher a próxima instrução a implementar.
