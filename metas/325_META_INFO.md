# Meta 325 — Registrar o destino `0x2c6d0` do salto por registrador

## Objetivo
Registrar o destino `0x2c6d0` do salto por registrador em `0x2c7c0` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 324 semeou `0x2c470`; o runtime passou pela chamada em `0x2c7b1`.
- A execução parou em `Unresolved JmpReg at 0x2C7C0`, alvo `0x2c6d0`.
- Após semear `0x2c6d0`, o runtime avançou e parou em `Unresolved JmpMemDisp at 0x2FB67`, alvo `0x18d010`.

## Escopo
Adicionar `0x2c6d0` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x2c6d0` é emitido e o runtime passa pelo salto, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
