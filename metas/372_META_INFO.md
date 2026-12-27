# Meta 372 — Registrar destino guest `0x5BE6A0` da chamada em `0x5BD571`

## Objetivo

Registrar o destino guest `0x5BE6A0` observado no `CallReg` em `0x5BD571` durante o startup do Limbo.

## Evidência

- A Meta 371 resolveu `sceKernelDebugRaiseExceptionOnReleaseMode`; CTest passou 6/6 e a build canônica terminou com código 0.
- O runtime passou pelo import no slot `0x628650`.
- O runtime agora informa `Unresolved CallReg at 0x5BD571`, destino guest `0x5BE6A0`.

## Escopo e critérios

Confirmar e adicionar `0x5BE6A0` ao manifesto cumulativo `tools/seeds/limbo.txt`, se for código guest executável. CTest deve passar 6/6, a build canônica deve terminar com código 0 e o runtime deve ultrapassar o alvo ou revelar o próximo bloqueio. Não declarar primeiro frame sem evidência direta.
