# Status — Meta 50

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `OpKind::UcomissXmmXmm` e `OpKind::UcomisdXmmXmm` em `op_kind.hpp`.
- [x] Decodificar `0x0F 0x2E` / `0x2F` (`ucomiss`, `ucomisd`, `comiss`, `comisd`) no `X86Lifter`.
- [x] Emitir comparação escalar com `std::isnan` (`<cmath>`) e atualização de `zf`/`cf`/`sf` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
