# Status — Meta 48

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar `BswapReg`, `PopcntRegReg`, `LzcntRegReg` e `TzcntRegReg` em `OpKind`.
- [x] Decodificar `bswap` (`0x0F 0xC8..0xCF`) e `popcnt`/`lzcnt`/`tzcnt` (`0xF3 0x0F`) no `X86Lifter`.
- [x] Emitir código C++20 (`<bit>` com `std::popcount`, `std::countl_zero`, `std::countr_zero` e inversão de bytes portátil) no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
