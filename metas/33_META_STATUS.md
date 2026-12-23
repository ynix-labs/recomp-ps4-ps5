# Status — Meta 33

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::JmpRipRelMem` em `op_kind.hpp`.
- [x] Decodificar `0xFF 0x25 <disp32>` (`jmp qword ptr [rip + disp32]`) no `X86Lifter` e tratar como terminador de bloco.
- [x] Emitir despacho direto (via `call_targets`) e fallback dinâmico (via `SyncManager` + `mem.read64`) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
