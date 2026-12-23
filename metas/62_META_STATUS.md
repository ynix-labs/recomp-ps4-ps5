# Status — Meta 62

## Estado: Pendente

## Checklist
- [ ] Adicionar `OpKind::PushMem` e `OpKind::PopMem` em `op_kind.hpp`.
- [ ] Decodificar `0xFF /6` e `0x8F /0` com `[base + disp]` no `X86Lifter`.
- [ ] Emitir `push64`/`pop64` com `MemorySpace` no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
