# Meta 101 — Distribuição do Opcode Após REX.W `0x48` Desconhecido

## Objetivo
Identificar quais opcodes aparecem após `REX.W` (`0x48`) nos pontos classificados como desconhecidos em `PPSA21703/eboot.bin`, para escolher uma próxima correção do lifter baseada em frequência.

## Escopo
1. Contabilizar o byte seguinte quando uma instrução desconhecida começa por `0x48`.
2. Exibir o top 16 em `--coverage`.
3. Testar a contagem e medir o ELF PS5 real.
