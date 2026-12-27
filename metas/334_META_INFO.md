# Meta 334 — Registrar o destino `0x1b7b60` da chamada por registrador

## Objetivo
Investigar o destino `0x1b7b60` da chamada por registrador em `0x3acda` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 333 semeou `0x3aca0`; o runtime passou pela chamada em `0x3a2d3`.
- A execução parou em `Unresolved CallReg at 0x3ACDA`, destino `0x1b7b60`.

## Escopo
Adicionar `0x1b7b60` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x1b7b60` é emitido e a execução passa pela chamada ou revela o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
