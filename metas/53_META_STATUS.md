# Status — Meta 53

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `MovssXmmMem`, `MovssMemXmm`, `MovsdXmmMem` e `MovsdMemXmm` em `OpKind`.
- [x] Decodificar `F3`/`F2 0F 10/11` com `[base + disp]` (incluindo `[rsp+disp]`) no `X86Lifter`.
- [x] Emitir leitura/escrita em `MemorySpace` (4 e 8 bytes) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
