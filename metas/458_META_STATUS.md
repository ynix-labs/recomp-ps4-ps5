# Status — Meta 458

## Estado: Concluída (100%)

- [x] Registrar o erro `CallMemDisp` em `0x244766` e o destino `0x2447C0`.
- [x] Determinar que o callsite lê um ponteiro de função em `[this + 0x10]`; `ctx.regs[12]` no log não é uma vtable.
- [x] Adicionar `0x2447C0` ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar testes de ferramentas (14/14), CTest (6/6) e build canônica (`limbo: 0`).
- [x] Confirmar que o runtime passou por `0x244766` e registrar o próximo bloqueio.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 457: testes de ferramentas 14/14; CTest 6/6; build canônica código 0.
- Runtime: passou por `0x25042 → 0x3E010`; `HLE=517`, syscalls desconhecidas=0.
- Novo bloqueio: `CallMemDisp 0x244766 → 0x2447C0`, `this=0x505600`, vtable `0x0`.
- Resultado: o destino `0x2447C0` foi executado. O runtime avançou até `CallMemDisp 0x2448B2 → 0x245DF0`, com vtable `0x506E70`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
