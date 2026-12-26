# Meta 321 — Registrar o alvo vtable `0x197cb0`

## Objetivo
Registrar o destino `0x197cb0` da chamada em `0x3074f` e medir o próximo estado do bootstrap do Limbo.

## Evidência inicial
- A Meta 320 adicionou `0x30720`; o runtime passou pela função e avançou até `Unresolved CallMemDisp at 0x3074F`.
- O log registra `this=0x15f6140`, vtable `0x501250` e alvo `0x197cb0`.
- A sessão chegou a `sceVideoOutOpen`, `sceVideoOutAddFlipEvent` e `sceVideoOutSetBufferAttribute`, mas não apresentou janela nem frame.
- Após semear `0x197cb0`, o runtime passou pelo alvo e parou em `Unresolved JmpMemDisp at 0x73077`, destino `0x2c6c0`.

## Escopo
Adicionar `0x197cb0` ao manifesto cumulativo, regenerar e compilar uma build do Limbo, executar e registrar o próximo bloqueio, mantendo falhas indiretas explícitas.

## Critérios de conclusão
- O alvo `0x197cb0` é emitido e a execução passa pela chamada, revelando o próximo erro específico.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
