# Meta 458 — Registrar a função chamada pelo ponteiro em `0x244766`

## Objetivo

Registrar o destino `0x2447C0` lido do campo `this + 0x10` em `0x244766`, para que o dispatcher encontre e execute a função guest.

## Evidência

- A Meta 457 adicionou o destino `0x3E010`; a build canônica compilou, CTest passou 6/6 e o runtime ultrapassou o bloqueio anterior.
- O callsite calcula `this=0x505600` em `0x24475F` e lê o ponteiro em `[this + 0x10]`, cujo valor observado é `0x2447C0`.
- `ctx.regs[12]` é o deslocamento do índice, não um ponteiro de vtable; o log de vtable zero é uma interpretação incorreta do diagnóstico genérico e não representa a causa do erro.

## Critérios

- Adicionar `0x2447C0` ao manifesto cumulativo e ao teste de encaminhamento.
- Confirmar que o runtime passa pelo callsite e registrar o próximo bloqueio.
- Regenerar/compilar a build canônica, rodar CTest e executar Limbo.
- Atualizar documentação e publicar a meta no GitHub.
