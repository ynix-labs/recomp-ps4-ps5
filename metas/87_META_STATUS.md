# Status — Meta 87

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar variantes `VEX` em `OpKind`.
- [x] Decodificar prefixos `VEX` (`0xC4`/`0xC5`) e instruções AVX escalares/vetoriais no `X86Lifter`.
- [x] Emitir `VexZeroUpper`, `VexBitwise3Op`, `VexScalarFloat3Op` e `VexScalarFloat3OpMem` no `CppEmitter`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (5/5 suítes aprovadas).
- [x] Medir nova cobertura em `PPSA21703/eboot.bin`: saltou de **`52,01%` para `87,42%`** (`329.425 / 376.830` instruções decodificadas).
- [x] Atualizar documentação em `docs/`.
