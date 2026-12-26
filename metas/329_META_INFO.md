# Meta 329 — Registrar o alvo vtable `0x18cf70`

## Objetivo
Registrar o destino `0x18cf70` da chamada indireta em `0x30259` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 328 semeou `0x18d080`; a execução passou pela chamada em `0x18d070`.
- O runtime parou em `Unresolved CallMemDisp at 0x30259`, com `this=0x1609e90`, vtable `0x5008a0` e alvo `0x18cf70`.
- Após semear `0x18cf70`, o runtime passou pela chamada e parou em `Unresolved JmpReg at 0x1BAFB8`, calculando o destino `0x1bafba`.
- O C++ gerado confirma um despacho por tabela: base `0x1bb19c`, entrada signed `-0x1e2` no primeiro caso, resultando em `0x1bafba`.

## Escopo
Adicionar `0x18cf70` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x18cf70` é emitido e a execução passa pela chamada, identificando o despacho por tabela seguinte.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
