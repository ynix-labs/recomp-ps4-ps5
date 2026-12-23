# Status — Meta 63

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::CallMemDisp` e `OpKind::JmpMemDisp` em `op_kind.hpp`.
- [x] Decodificar `0xFF /2` e `0xFF /4` com `[reg + disp]` (incluindo `[rsp+disp]`) no `X86Lifter` e tratar `JmpMemDisp` como terminador de bloco.
- [x] Emitir despacho dinâmico via `SyncManager::instance().find_function(mem.read64(...))` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
