# Meta 361 — Implementar HLE de `sigprocmask`

## Objetivo

Resolver o import de libkernel `aPcyptbOiZs#A#B` identificado como `sigprocmask` em `guest_pc=0x6287F0`, mantendo o estado da máscara de sinais por contexto guest.

## Evidência

- Após a Meta 360, o runtime não para mais em `VkTAsrZDcJ0#A#B` (`sigfillset`) no slot `0x6287E8`.
- A execução alcança o slot dinâmico `0x6287F0` e registra `Unresolved import aPcyptbOiZs#A#B`.
- O catálogo público de NIDs associa `aPcyptbOiZs` a `sigprocmask` em libkernel.

## Escopo

Registrar o NID no `NidResolver`; manter `sigset_t` de 128 bits em cada `CpuContext`; implementar `SIG_BLOCK`, `SIG_UNBLOCK` e `SIG_SETMASK`, copiar `oldset` quando solicitado e impedir bloqueio de SIGKILL (9) e SIGSTOP (17). Retornar `EINVAL` (`22`) para ação inválida.

## Critérios de conclusão

- Testes cobrem set/query, combinação de máscaras e rejeição de ação inválida.
- O build raiz e CTest passam; o runtime do Limbo resolve o import e avança além de `0x6287F0` ou revela o próximo bloqueio.
- A build canônica e o resultado CLI ficam registrados.
- Não declarar primeiro frame sem evidência direta.
