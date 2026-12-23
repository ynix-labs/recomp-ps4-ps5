# Meta 169 — Diagnóstico de opcodes `0F 38` na coverage

## Objetivo
Expor no relatório de coverage a distribuição do terceiro byte após `0F 38` para que lacunas SSSE3/SSE4 sejam priorizadas por frequência real em PPSA21703.

## Medição inicial
- PPSA21703 apresenta 35.564 instruções desconhecidas (7,6516% de 464.792 examinadas).
- O relatório agrupa 1.347 casos pelo segundo byte `0x38`, sem indicar o opcode de três bytes.
- A implementação de `PSHUFB` passou testes e compilação do projeto gerado, mas a coverage global exibida permaneceu em 92,3484%.

## Escopo
1. Contabilizar o byte seguinte a `0F 38` somente quando os bytes ainda forem desconhecidos no contexto de decode.
2. Mostrar os 16 casos mais frequentes e adicionar teste do relatório.
3. Rodar build, `ctest` e coverage de PPSA21703.
