# Status — Meta 59

## Estado: Concluída (100%)

## Checklist
- [x] Emitir `MovSizedRegMem`/`MovSizedMemReg` com `scale = 4` para `0x89`/`0x8B` de 32 bits (`!rex_w && !pfx_66`) no `X86Lifter`.
- [x] Adicionar testes de distinção 32-bit vs 64-bit em `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
