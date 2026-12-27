# Meta 336 — Registrar o destino `0x1b7920` da chamada por registrador

## Objetivo
Registrar o destino `0x1b7920` da chamada por registrador em `0x3eb59` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 335 semeou `0x3ebc0`; o runtime passou pela chamada em `0x700f1`.
- A execução parou em `Unresolved CallReg at 0x3EB59`, destino `0x1b7920`.
- Após semear `0x1b7920`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x1940A4`, alvo `0x1b94d0`.

## Escopo
Adicionar `0x1b7920` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x1b7920` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
