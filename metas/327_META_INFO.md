# Meta 327 — Registrar o alvo vtable `0x18d060`

## Objetivo
Registrar o destino `0x18d060` da chamada indireta em `0x2fde3` e medir o próximo estado do bootstrap do Limbo.

## Evidência inicial
- A Meta 326 semeou `0x18d010`; a execução passou pelo salto em `0x2fb67`.
- O runtime parou em `Unresolved CallMemDisp at 0x2FDE3`, com `this=0x1609e90`, vtable `0x5008a0` e alvo `0x18d060`.
- Após semear `0x18d060`, o runtime passou pela chamada e parou em `Unresolved CallMemDisp at 0x18D070`, alvo `0x18d080`.

## Escopo
Adicionar `0x18d060` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x18d060` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
