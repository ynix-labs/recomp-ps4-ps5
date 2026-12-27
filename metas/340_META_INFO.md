# Meta 340 — Registrar o alvo vtable `0x18c4f0`

## Objetivo
Registrar o alvo `0x18c4f0` da chamada indireta em `0x1a7d04` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 339 semeou `0x2d190`; o runtime passou pela chamada em `0x18c414`.
- A execução parou em `Unresolved CallMemDisp at 0x1A7D04`, com `this=0x158a590`, vtable `0x500800` e alvo `0x18c4f0`.
- Após semear `0x18c4f0`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x18C591`, alvo `0x2d0f0`.

## Escopo
Adicionar `0x18c4f0` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x18c4f0` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
