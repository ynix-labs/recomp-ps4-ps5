# Meta 91 — Relatório dos Bytes de Opcode Não Decodificados no `--coverage`

## Objetivo
Expor no relatório `--coverage` os bytes que iniciam instruções classificadas como `Unknown`, ordenados por frequência, para priorizar o próximo incremento do lifter com dados reais de `PPSA21703/eboot.bin`.

## Escopo
1. Adicionar ao `CoverageReport` um histograma dos bytes desconhecidos lidos nos segmentos executáveis.
2. Exibir os 16 bytes mais frequentes na CLI, com contagem e percentual sobre as instruções desconhecidas.
3. Adicionar teste unitário da contagem/ordenação e validar a cobertura real de PS5 após a mudança.

## Critério de conclusão
O relatório mantém as métricas existentes, mostra os bytes desconhecidos mais frequentes em ordem decrescente, e `ctest` passa em 5/5 suítes.
