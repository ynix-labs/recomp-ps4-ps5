# Status — Meta 49

## Estado: Pendente

## Checklist
- [ ] Reconhecer prefixo `0xF0` (`lock`) e adicionar `XchgRegReg` / `CmpxchgRegReg` em `OpKind`.
- [ ] Decodificar `0x87`, `0x91..0x97` e `0x0F 0xB1` no `X86Lifter`.
- [ ] Emitir `xchg` e `cmpxchg` no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
