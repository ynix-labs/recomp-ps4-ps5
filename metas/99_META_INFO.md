# Meta 99 — Distribuição do Segundo Byte nos Desconhecidos `0x0F`

## Objetivo
Identificar quais opcodes de dois bytes iniciados por `0x0F` são mais comuns entre as instruções desconhecidas do ELF PS5.

## Escopo
1. Contabilizar o byte seguinte de instruções `Unknown` que começam por `0x0F`.
2. Exibir até 16 valores mais frequentes em `--coverage`.
3. Testar o relatório, rodar `ctest` e medir `PPSA21703/eboot.bin` para escolher a Meta 100.
