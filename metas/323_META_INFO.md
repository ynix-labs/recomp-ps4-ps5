# Meta 323 — Registrar o destino de salto `0x2c7a0`

## Objetivo
Registrar o destino `0x2c7a0` do salto indireto em `0x730a7` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 322 semeou `0x2c6c0`; o runtime passou por `0x73077`.
- A execução parou em `Unresolved JmpMemDisp at 0x730A7`, com `this=0x2470`, vtable `0x4f00a0` e alvo `0x2c7a0`.
- Após semear `0x2c7a0`, o runtime passou por `0x730a7` e parou em `Unresolved CallMemDisp at 0x2C7B1`, alvo `0x2c470`.

## Escopo
Adicionar `0x2c7a0` ao manifesto cumulativo de seeds, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x2c7a0` é emitido e o runtime passa pelo salto, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
