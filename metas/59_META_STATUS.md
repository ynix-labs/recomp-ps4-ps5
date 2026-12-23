# Status — Meta 59

## Estado: Pendente

## Checklist
- [ ] Emitir `MovSizedRegMem`/`MovSizedMemReg` com `scale = 4` para `0x89`/`0x8B` de 32 bits (`!rex_w && !pfx_66`) no `X86Lifter`.
- [ ] Adicionar testes de distinção 32-bit vs 64-bit em `test_recomp.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
