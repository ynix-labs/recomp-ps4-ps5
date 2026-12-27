# Meta 337 — Registrar o alvo vtable `0x1b94d0`

## Objetivo
Registrar o alvo `0x1b94d0` da chamada indireta em `0x1940a4` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 336 semeou `0x1b7920`; o runtime passou pela chamada em `0x3eb59`.
- A execução parou em `Unresolved CallMemDisp at 0x1940A4`, com `this=0x1649b30`, vtable `0x502d10` e alvo `0x1b94d0`.
- Após semear `0x1b94d0`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x361E7C`, alvo `0x1b8ed0`.

## Escopo
Adicionar `0x1b94d0` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x1b94d0` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
