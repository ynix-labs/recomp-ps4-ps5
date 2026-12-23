# Status — Meta 35

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::CmovccRegReg` e `OpKind::SetccReg` em `op_kind.hpp`.
- [x] Decodificar `0x0F 0x40..0x4F` (`cmovcc`) e `0x0F 0x90..0x9F` (`setcc`) no `X86Lifter`.
- [x] Emitir expressões condicionais via `cond_expr` compartilhado no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
