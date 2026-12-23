# Status — Meta 51

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `SubsdRegReg`, `MulsdRegReg`, `DivsdRegReg`, `MovqXmmReg` e `MovqRegXmm` em `OpKind`.
- [x] Decodificar `F2 0F 5C/59/5E` e `66 0F 6E/7E` no `X86Lifter`.
- [x] Emitir operações `.f64[0]` e transferência `xmm` ↔ `regs` (32/64 bits) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
