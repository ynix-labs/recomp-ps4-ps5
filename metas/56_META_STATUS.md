# Status — Meta 56

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `ShufpsXmmImm` e `PshufdXmmImm` em `OpKind`.
- [x] Decodificar `0x0F 0xC6` e `66 0F 70` (`imm8`) no `X86Lifter`.
- [x] Emitir permutação de 4 lanes `.u32` (segura contra aliasing) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
