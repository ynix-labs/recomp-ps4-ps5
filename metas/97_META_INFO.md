# Meta 97 — Histograma do Opcode Após Prefixo `0x66` nos Desconhecidos

## Objetivo
Identificar as instruções mais frequentes que começam por `0x66` e continuam desconhecidas em `PPSA21703/eboot.bin`, para orientar o próximo incremento de SSE2/lifter.

## Escopo
1. Contabilizar o byte seguinte a `0x66` nas instruções `Unknown` observadas em segmentos executáveis.
2. Exibir os 16 bytes seguintes mais frequentes em `--coverage`.
3. Testar contagem e ordenação e medir o resultado real do PS5.
