# Status — Meta 64

## Estado: Pendente

## Checklist
- [ ] Adicionar `OpKind::RolRegImm` e `OpKind::RorRegImm` em `op_kind.hpp`.
- [ ] Decodificar `0xC1 /0 /1` e `0xD1 /0 /1` no `X86Lifter`.
- [ ] Emitir `std::rotl` / `std::rotr` (`<bit>`) no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
