# Meta 332 — Registrar o alvo vtable `0x1bba00`

## Objetivo
Registrar o alvo `0x1bba00` da chamada indireta em `0x1bac50` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 331 semeou `0x1bb678`; o runtime passou pelo salto em `0x1bb63e`.
- A execução parou em `Unresolved CallMemDisp at 0x1BAC50`, com `this=0x16173d0`, vtable `0x503000` e destino `0x1bba00`.
- O preflight decodifica duas instruções desde `0x1bba00`; o destino não está no C++ gerado.
- Após semear `0x1bba00`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x3A2D3`, alvo `0x3aca0`.

## Escopo
Adicionar `0x1bba00` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x1bba00` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
