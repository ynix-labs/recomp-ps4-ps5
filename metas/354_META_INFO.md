# Meta 354 — Registrar o destino vtable `0x588770`

## Objetivo

Levantar e registrar o alvo virtual `0x588770` observado na chamada em `0x58ca7e`.

## Evidência

- A Meta 353 adicionou `0x574950` ao manifesto e o Limbo avançou além desse alvo.
- O runtime informa `this=0x2642d80`, vtable `0x2642cc0` e `guest=0x588770` na chamada virtual `0x58ca7e`.
- O destino ainda não está registrado no executável atual.

## Escopo

Inspecionar os bytes e o contexto do destino da vtable. Se for código guest válido, adicioná-lo ao manifesto cumulativo e validar com CTest e uma execução da build canônica do Limbo.

## Critérios de conclusão

- A origem do destino e sua validade como código guest são confirmadas.
- Um teste cobre a passagem do seed ou o mecanismo mínimo necessário.
- CTest e build passam; a execução comprova avanço ou mostra o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
