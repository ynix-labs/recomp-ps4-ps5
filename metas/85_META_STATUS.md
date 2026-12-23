# Status — Meta 85

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar constantes `PT_SCE_DYNLIBDATA` e tags `DT_SCE_*` em `elf64_constants.hpp`.
- [x] Implementar leitura de símbolos e relocações via `PT_DYNAMIC` / `DT_SCE_SYMTAB_SZ` / `DT_JMPREL` / `DT_RELA` no `BinaryLoader`.
- [x] Adicionar testes no `test_recomp.cpp` e validar via `ctest` (5/5 suítes aprovadas).
- [x] Revalidar `--coverage` no `eboot.bin` de PS5 (`PPSA21703`): `664` símbolos e `58.118` relocações extraídos.
- [x] Atualizar documentação em `docs/`.
