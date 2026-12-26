# Meta 328 — Registrar o alvo vtable `0x18d080`

## Objetivo
Registrar o destino `0x18d080` da chamada em `0x18d070` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 327 semeou `0x18d060`; o runtime passou por `0x2fde3`.
- A execução parou em `Unresolved CallMemDisp at 0x18D070`, com `this=0x1609e90`, vtable `0x5008a0` e alvo `0x18d080`.
- Após semear `0x18d080`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x30259`, alvo `0x18cf70`.

## Escopo
Adicionar `0x18d080` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x18d080` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
