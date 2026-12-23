# Status — Meta 58

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `MovSizedRegMem` e `MovSizedMemReg` em `OpKind`.
- [x] Decodificar `0x88`, `0x8A`, `0x66 0x89`/`0x8B` e `0x0F 0xB6/0xB7` com `[base + disp]` no `X86Lifter`.
- [x] Emitir leitura/escrita 1/2 bytes em `MemorySpace` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
