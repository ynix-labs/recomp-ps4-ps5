# Status — Meta 60

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `mem_disp` em `DecodedInsn` e `AddRegMem`, `SubRegMem`, `CmpRegMem`, `CmpMemImm` em `OpKind`.
- [x] Decodificar `0x03`, `0x2B`, `0x3B` e `0x83 /7` com operando de memória `[base + disp]` no `X86Lifter`.
- [x] Emitir leitura em `MemorySpace` e atualização de flags (`zf`, `sf`, `cf`) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
