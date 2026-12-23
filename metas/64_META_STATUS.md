# Status — Meta 64

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::RolRegImm` e `OpKind::RorRegImm` em `op_kind.hpp`.
- [x] Decodificar `0xC1 /0 /1` e `0xD1 /0 /1` no `X86Lifter`.
- [x] Emitir `std::rotl` / `std::rotr` (`<bit>`) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
