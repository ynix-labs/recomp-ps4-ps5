# Status — Meta 52

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `Cvtss2sdXmmXmm`, `Cvtsd2ssXmmXmm`, `SqrtssXmmXmm` e `SqrtsdXmmXmm` em `OpKind`.
- [x] Decodificar `0x0F 0x5A` e `0x0F 0x51` (`F3`/`F2`) no `X86Lifter`.
- [x] Emitir conversões `float` ↔ `double` e `std::sqrt` (`<cmath>`) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
