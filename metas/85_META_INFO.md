# Meta 85 — Parser de `PT_SCE_DYNLIBDATA` (`DT_SCE_SYMTAB` / `DT_SCE_JMPREL` / `DT_SCE_STRTAB`) no `BinaryLoader`

## Objetivo
Resolver a lacuna identificada no *Smoke Test Cross-Gen* (Meta 83): binários de PS4 e PS5 (`ET_SCE_EXEC` / `ET_SCE_DYNAMIC`) armazenam sua tabela dinâmica de símbolos, strings de NIDs e relocações PLT/JMPREL dentro do segmento proprietário `PT_SCE_DYNLIBDATA` (`0x61000000`) usando tags dinâmicas específicas (`DT_SCE_SYMTAB`, `DT_SCE_STRTAB`, `DT_SCE_JMPREL`, `DT_SCE_PLTRELSZ`, `DT_SCE_SYMTAB_SZ`), fazendo com que o parser ELF padrão enxergue `Symbols: 0` e `Relocations: 0`.

## Escopo
1. **Tags Dinâmicas & Segmento `PT_SCE_DYNLIBDATA` (`include/loader/elf64.hpp`)**:
   - Adicionar constantes `PT_SCE_DYNLIBDATA` (`0x61000000`) e tags `DT_SCE_*` (`DT_SCE_STRTAB = 0x61000035`, `DT_SCE_SYMTAB = 0x61000039`, `DT_SCE_SYMTAB_SZ = 0x6100003F`, `DT_SCE_JMPREL = 0x61000029`, `DT_SCE_PLTRELSZ = 0x6100002D`, `DT_SCE_STRSZ = 0x61000037`).
2. **`BinaryLoader` (`src/loader/binary_loader.cpp`)**:
   - Localizar `PT_SCE_DYNLIBDATA` (ou `PT_DYNAMIC` com offsets baseados em `p_offset` do segmento `PT_SCE_DYNLIBDATA`) para extrair símbolos dinâmicos, NIDs e relocações `R_X86_64_JUMP_SLOT`.
3. **Testes & Smoke Test (`tests/test_recomp.cpp` + `PPSA21703/eboot.bin`)**:
   - Validar extração de símbolos/relocações via `PT_SCE_DYNLIBDATA` no `ctest` e medir o novo resultado no `eboot.bin` de PS5.
