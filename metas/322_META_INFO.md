# Meta 322 — Registrar o alvo de salto `0x2c6c0`

## Objetivo
Investigar o destino `0x2c6c0` do salto indireto em `0x73077` e avançar o bootstrap do Limbo com diagnóstico explícito.

## Evidência inicial
- A Meta 321 semeou `0x197cb0`; o runtime passou pela chamada em `0x3074f`.
- A execução parou em `Unresolved JmpMemDisp at 0x73077`, com `this=0x2470`, vtable `0x4f00a0` e alvo `0x2c6c0`.
- O preflight do ELF decodifica seis instruções a partir de `0x2c6c0` até `0x2c6c9`, mas a função ainda não está no C++ gerado.

## Escopo
Adicionar `0x2c6c0` ao manifesto de seeds do Limbo, regenerar e compilar uma build única, executar e registrar o próximo ponto de parada.

## Critérios de conclusão
- O alvo `0x2c6c0` é emitido e o runtime passa pelo salto ou revela o próximo bloqueio.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
