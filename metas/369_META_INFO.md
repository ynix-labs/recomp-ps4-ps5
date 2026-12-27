# Meta 369 — Registrar o destino vtable guest `0x5857E0` do Limbo

## Objetivo

Registrar e validar o destino guest `0x5857E0` observado na chamada indireta `CallMemDisp` em `0x58CA7E`.

## Evidência

- A Meta 368 implementou o import POSIX `msync` (`tZY4+SZNFhA`); o runtime ultrapassou o slot `0x6287F8`.
- Execução canônica: `Unresolved CallMemDisp at 0x58CA7E`.
- O despacho reportou `this=0x629380`, vtable `0x2642D20` e destino guest `0x5857E0`.
- O CTest passou 6/6 e a build canônica do Limbo terminou com código 0 antes desta medição.

## Escopo

Confirmar que `0x5857E0` é código guest executável omitido do registro de funções e, se confirmado, adicioná-lo ao manifesto cumulativo `tools/seeds/limbo.txt`. Regenerar e validar a build canônica; manter o próximo bloqueio do runtime explícito.

## Critérios de conclusão

- O alvo `0x5857E0` é emitido e registrado no `SyncManager` pela geração canônica.
- CTest passa 6/6 e a build canônica termina com código 0.
- A execução ultrapassa `0x58CA7E` ou apresenta o próximo erro real com diagnóstico.
- Não declarar primeiro frame sem evidência direta.
