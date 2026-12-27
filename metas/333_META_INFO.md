# Meta 333 — Registrar o alvo vtable `0x3aca0`

## Objetivo
Registrar o alvo `0x3aca0` da chamada indireta em `0x3a2d3` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 332 semeou `0x1bba00`; o runtime passou pela chamada em `0x1bac50`.
- A execução parou em `Unresolved CallMemDisp at 0x3A2D3`, com `this=0x4670`, vtable `0x4f0b40` e destino `0x3aca0`.
- Após semear `0x3aca0`, o runtime avançou e parou em `Unresolved CallReg at 0x3ACDA`, alvo `0x1b7b60`.

## Escopo
Adicionar `0x3aca0` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x3aca0` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
