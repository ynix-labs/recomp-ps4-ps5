# Status — Meta 62

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::PushMem` e `OpKind::PopMem` em `op_kind.hpp`.
- [x] Decodificar `0xFF /6` e `0x8F /0` com `[base + disp]` (incluindo `[rsp+disp]`) no `X86Lifter`.
- [x] Emitir `mem.push64` / `mem.pop64` com `MemorySpace` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
