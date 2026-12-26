# Meta 324 — Registrar o alvo vtable `0x2c470`

## Objetivo
Registrar o destino `0x2c470` da chamada indireta em `0x2c7b1` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 323 semeou `0x2c7a0`; o runtime passou pelo salto em `0x730a7`.
- A execução parou em `Unresolved CallMemDisp at 0x2C7B1`, com `this=0x2470`, vtable `0x4f00a0` e alvo `0x2c470`.
- Após semear `0x2c470`, o runtime avançou e parou em `Unresolved JmpReg at 0x2C7C0`, alvo `0x2c6d0`.

## Escopo
Adicionar `0x2c470` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x2c470` é emitido e o runtime passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
