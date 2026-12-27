# Meta 339 — Registrar o alvo vtable `0x2d190`

## Objetivo
Registrar o alvo `0x2d190` da chamada indireta em `0x18c414` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 338 semeou `0x1b8ed0`; o runtime passou pela chamada em `0x361e7c`.
- A execução parou em `Unresolved CallMemDisp at 0x18C414`, com `this=0x158e8f0`, vtable `0x4f01e0` e alvo `0x2d190`.
- Após semear `0x2d190`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x1A7D04`, alvo `0x18c4f0`.

## Escopo
Adicionar `0x2d190` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x2d190` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
