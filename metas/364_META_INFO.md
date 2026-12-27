# Meta 364 — Registrar o destino guest `0x5C87F0` da chamada indireta em `0x5C8B71`

## Objetivo

Investigar e registrar o destino guest `0x5C87F0`, observado na chamada indireta `CallMemDisp` em `0x5C8B71` durante o bootstrap do Limbo.

## Evidência

- A Meta 363 implementou o import `mmap` e a execução do Limbo passou por `0x6287D0`.
- A nova execução parou com `Unresolved CallMemDisp at 0x5C8B71`.
- Telemetria: `this=0x6342A0`, vtable `0x6342A0`, alvo guest `0x5C87F0`.

## Escopo

Inspecionar a instrução indireta, os bytes da tabela e o destino guest no ELF recompilado. Se o destino for código válido omitido da recompilação, registrar `0x5C87F0` no manifesto cumulativo do Limbo, adicionar um teste para a preservação do seed e validar build, CTest e runtime.

## Critérios de conclusão

- Origem e validade do alvo `0x5C87F0` confirmadas.
- O mecanismo necessário para registrar o destino possui teste de regressão.
- CTest e build canônica passam; o runtime ultrapassa a chamada ou apresenta o próximo bloqueio explícito.
- Não declarar primeiro frame sem evidência direta.
