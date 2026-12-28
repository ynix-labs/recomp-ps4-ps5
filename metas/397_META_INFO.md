# Meta 397 — Registrar o destino vtable `0x1B9580` do Limbo

## Objetivo

Registrar o destino guest `0x1B9580` da chamada virtual em `0x1B92D0`, observada após o salto indireto `0x1B919C` avançar com a seed da Meta 396.

## Evidências iniciais

- O runtime passou por `0x1B919C` e executou o bloco `0x1B920F`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1B92D0`, com `this=0x171DB50`, vtable `0x502D10` e destino guest `0x1B9580`.
- Não houve submit GNM nem flip; o primeiro frame segue pendente.

## Critérios

- Confirmar que `0x1B9580` é destino guest válido no ELF e no contexto da vtable `0x502D10`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar/compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Medir o próximo gargalo ou evento de submit/flip.
- Atualizar documentação e publicar no GitHub.

## Limite

Registrar o alvo não comprova primeiro frame; é necessário observar um flip real.
