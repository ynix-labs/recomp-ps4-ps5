# Meta 357 — Implementar `FXSAVE` no contexto x86-64

## Objetivo

Lifter/emitter deve preservar a instrução `FXSAVE [RDI+0x120]` encontrada no bootstrap de Limbo em `guest_pc=0x5C8416`, sem perder o alinhamento da decodificação.

## Evidência

- Após resolver `__tls_get_addr`, Limbo avança até `guest_pc=0x5c8418` e falha ao ler `0x9e3779b97f4a7c00`.
- O C++ gerado marca `0x5c8416` e `0x5c8417` como opcodes não tratados e então decodifica incorretamente os bytes seguintes.
- `libc.prx` no offset `0x54416` contém `0f ae 87 20 01 00 00`, codificação de `FXSAVE [RDI+0x120]`.

## Escopo

Implementar a decodificação e emissão de `FXSAVE` para operando de memória, armazenando o estado x87/MXCSR/XMM representado pelo `CpuContext`. Implementar e testar `FXRSTOR` correspondente se necessário para que o estado salvo possa ser restaurado pelo fluxo guest.

## Critérios de conclusão

- Testes cobrem os bytes do alvo e a imagem FXSAVE emitida em memória guest.
- CTest, build canônica e runtime do Limbo passam pela instrução ou deixam um próximo bloqueio explícito.
- Não declarar primeiro frame sem evidência direta.
