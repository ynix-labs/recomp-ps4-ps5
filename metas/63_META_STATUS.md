# Status — Meta 63

## Estado: Pendente

## Checklist
- [ ] Adicionar `OpKind::CallMemDisp` e `OpKind::JmpMemDisp` em `op_kind.hpp`.
- [ ] Decodificar `0xFF /2` e `0xFF /4` com `[reg + disp]` no `X86Lifter`.
- [ ] Emitir despacho dinâmico via `SyncManager` no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
