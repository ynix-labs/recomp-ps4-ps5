# Meta 352 — Priorizar o alvo indireto `0x5cfd10`

## Objetivo

Fazer o lifter priorizar o alvo guest `0x5cfd10` chamado pelo wrapper recompilado em `0x5cfac0`, mesmo com o limite atual de 20.480 seeds.

## Evidência

- A Meta 351 eliminou os stubs HLE do caminho (`HLE=0`) e a execução avançou até `JmpRipRelMem` em `0x5cfac0`, que lê `0x5cfd10` da slot `0x62bef8`.
- `0x5cfd10` não aparece registrado no executável gerado.
- Um experimento temporário elevou o orçamento e descobriu 27.433 funções, mas `0x5cfd10` continuou ausente. Portanto, apenas aumentar o limite não resolve este alvo.

## Escopo

Adicionar o destino observado ao manifesto cumulativo do Limbo. Criar um teste sintético que prova que `additional_entry_points` são priorizados antes de seeds genéricas que atingem o teto. Regenerar/compilar/executar somente o Limbo.

## Critérios de conclusão

- Um teste com 20.480 seeds genéricas verifica que o endereço explícito no fim do conjunto é levantado.
- CTest permanece verde.
- A build e execução canônicas do Limbo registram se `0x5cfd10` foi resolvido e qual é o próximo bloqueio.
- Não declarar primeiro frame sem evidência visual/técnica direta.
