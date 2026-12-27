# Meta 342 — Registrar o alvo vtable `0x197b80`

## Objetivo
Investigar o alvo `0x197b80` da chamada indireta em `0x2d160` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 341 semeou `0x2d0f0`; o runtime passou pela chamada em `0x18c591`.
- A execução parou em `Unresolved CallMemDisp at 0x2D160`, com `this=0x15f6140`, vtable `0x501250` e alvo `0x197b80`.
- A execução após adicionar o alvo passou pelo despacho e alcançou uma chamada em `0x19387E`, destino guest `0x1B9810`.

## Escopo
Adicionar `0x197b80` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x197b80` é emitido e a execução passa pela chamada ou revela o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
