# Status — Meta 87

## Estado: Pendente

## Checklist
- [ ] Adicionar variantes `VEX` em `OpKind`.
- [ ] Decodificar prefixos `VEX` (`0xC4`/`0xC5`) e instruções AVX escalares/vetoriais no `X86Lifter`.
- [ ] Emitir `VexZeroUpper` e `VexScalarFloat3Op` no `CppEmitter`.
- [ ] Adicionar testes no `test_recomp.cpp` e validar via `ctest`.
- [ ] Medir novo percentual de cobertura em `PPSA21703/eboot.bin` e atualizar `docs/`.
