# Meta 365 — Registrar o destino guest `0x5C8E68` do salto em `0x5C8E2B`

## Objetivo

Investigar e registrar o alvo guest `0x5C8E68`, observado no `JmpReg` em `0x5C8E2B` após a Meta 364 semear `0x5C87F0`.

## Evidência

- A Meta 364 adicionou `0x5C87F0` ao manifesto de seeds; a função foi emitida como `sub_5c87f0`.
- O runtime ultrapassou `Unresolved CallMemDisp` em `0x5C8B71`.
- A execução parou em `Unresolved JmpReg at 0x5C8E2B`, alvo guest `0x5C8E68`.

## Escopo

Inspecionar o salto em `0x5C8E2B`, localizar a origem do endereço `0x5C8E68` e confirmar se é código guest válido omitido da recompilação. Se confirmado, adicioná-lo ao manifesto cumulativo, testar o encaminhamento e validar o Limbo.

## Critérios de conclusão

- A origem e a validade do alvo `0x5C8E68` estão confirmadas.
- O destino possui teste de regressão pelo mecanismo de seeds.
- CTest e build canônica passam; o runtime avança além do salto ou revela claramente o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
