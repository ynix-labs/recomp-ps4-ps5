# Meta 331 — Registrar o destino `0x1bb678` do salto indireto

## Objetivo
Registrar o destino `0x1bb678` do salto por registrador em `0x1bb63e` e medir a próxima etapa do bootstrap do Limbo.

## Evidência inicial
- A Meta 330 registrou os seis destinos da jump table em `0x1bafb8`; a execução passou por esse despacho.
- O runtime parou em `Unresolved JmpReg at 0x1BB63E`, destino `0x1bb678`.
- Após semear `0x1bb678`, o runtime avançou e parou em `Unresolved CallMemDisp at 0x1BAC50`, alvo `0x1bba00`.
- O preflight do ELF decodifica duas instruções a partir de `0x1bba00`; a função ainda não aparece no C++ gerado.

## Escopo
Adicionar `0x1bb678` ao manifesto cumulativo, regenerar e compilar uma build única do Limbo, executar e registrar o próximo bloqueio.

## Critérios de conclusão
- O alvo `0x1bb678` é emitido e a execução passa pelo salto, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
