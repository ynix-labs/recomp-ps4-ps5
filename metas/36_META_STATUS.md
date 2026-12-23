# Status — Meta 36

## Estado: Pendente

## Checklist
- [ ] Adicionar `index_reg`/`scale` em `DecodedInsn` e variantes SIB em `OpKind`.
- [ ] Decodificar `mov`/`lea` com SIB (`0x8B`, `0x89`, `0x8D`) no `X86Lifter`.
- [ ] Emitir cálculo de endereço efetivo SIB no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
