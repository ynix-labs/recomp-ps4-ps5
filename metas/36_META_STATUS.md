# Status — Meta 36

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `index_reg`/`scale` em `DecodedInsn` e variantes `MovRegMemSib`, `MovMemSibReg`, `LeaRegSib` em `OpKind`.
- [x] Decodificar `mov`/`lea` com SIB (`0x8B`, `0x89`, `0x8D`, `mod = 0/1/2` e `REX.X`) no `X86Lifter`.
- [x] Emitir cálculo de endereço efetivo SIB via `sib_addr_expr` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
