# Status — Meta 40

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar variantes `Cvtsi2ssXmmReg`, `Cvtsi2sdXmmReg`, `Cvttss2siRegXmm` e `Cvttsd2siRegXmm` em `OpKind`.
- [x] Decodificar `0x0F 0x2A` e `0x0F 0x2C` (`F2`/`F3` com `REX.W`) no `X86Lifter`.
- [x] Emitir conversões `xmm` ↔ `regs` (32/64 bits) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
