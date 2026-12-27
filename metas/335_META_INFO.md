# Meta 335 — Registrar o alvo vtable `0x3ebc0`

## Objetivo
Registrar o alvo `0x3ebc0` da chamada indireta em `0x700f1` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 334 semeou `0x1b7b60`; o runtime passou pela chamada por registrador em `0x3acda`.
- A execução parou em `Unresolved CallMemDisp at 0x700F1`, com `this=0x2cd0`, vtable `0x4f1030` e alvo `0x3ebc0`.
- Após semear `0x3ebc0`, o runtime avançou e parou em `Unresolved CallReg at 0x3EB59`, alvo `0x1b7920`.

## Escopo
Adicionar `0x3ebc0` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x3ebc0` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
