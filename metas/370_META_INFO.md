# Meta 370 — Registrar o destino guest `0x5BEAD0` da chamada em `0x5C7902`

## Objetivo

Investigar e registrar o alvo guest `0x5BEAD0` observado no `CallReg` em `0x5C7902` durante a inicialização do Limbo.

## Evidência

- A Meta 369 registrou `0x5857E0`; CTest passou 6/6 e a build canônica terminou com código 0.
- A execução passou pelo `CallMemDisp` em `0x58CA7E`.
- O runtime agora informa `Unresolved CallReg at 0x5C7902`, destino guest `0x5BEAD0`.

## Escopo

Confirmar que `0x5BEAD0` é código guest executável omitido do registro de funções e adicioná-lo ao manifesto cumulativo `tools/seeds/limbo.txt` se válido. Regenerar e validar a build canônica e registrar o próximo bloqueio do runtime.

## Critérios de conclusão

- O destino `0x5BEAD0` é emitido e registrado no `SyncManager` pela geração canônica.
- CTest passa 6/6 e a build canônica termina com código 0.
- O runtime ultrapassa `0x5C7902` ou apresenta o próximo erro real com diagnóstico.
- Não declarar primeiro frame sem evidência direta.
