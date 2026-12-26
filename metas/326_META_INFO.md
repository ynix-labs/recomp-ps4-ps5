# Meta 326 — Registrar o destino vtable `0x18d010`

## Objetivo
Registrar o destino `0x18d010` do salto indireto em `0x2fb67` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 325 semeou `0x2c6d0`; o runtime avançou além do salto em `0x2c7c0`.
- A execução parou em `Unresolved JmpMemDisp at 0x2FB67`, com `this=0x1609e90`, vtable `0x5008a0` e destino `0x18d010`.
- Após semear `0x18d010`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x2FDE3`, alvo `0x18d060`.

## Escopo
Adicionar `0x18d010` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x18d010` é emitido e a execução passa pelo salto, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
