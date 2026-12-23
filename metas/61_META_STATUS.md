# Status — Meta 61

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::MovMemImm` em `op_kind.hpp`.
- [x] Decodificar `0xC7 /0` com `[base + disp]` (incluindo `[rsp+disp]`) e `imm32` no `X86Lifter`.
- [x] Emitir escrita em `MemorySpace` (4/8 bytes) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
