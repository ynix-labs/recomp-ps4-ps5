# Meta 07 — Status: Módulos Dinâmicos (`.prx`/`.sprx`) & Realocações ELF64

> Info: [07_META_INFO](07_META_INFO.md) | Próxima Meta: [08_META_INFO](08_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Estruturas `Elf64_Rela`, `Elf64_Dyn`, `RelocationEntry` e `DynamicModuleInfo` criadas seguindo o padrão `include/loader/types/`.
- [x] `BinaryLoader` parseando `PT_DYNAMIC` (`DT_NEEDED`, `DT_SONAME`, `DT_STRTAB`) e `SHT_RELA` (`R_X86_64_RELATIVE`, `R_X86_64_JUMP_SLOT`, `R_X86_64_GLOB_DAT`) com resolução de nomes de símbolos.
- [x] `CppEmitter` gerando `apply_relocations(mem)` na inicialização do binário recompilado e CLI exibindo dependências `.prx`/`.sprx`.
- [x] Teste de ELF dinâmico (`ET_SCE_DYNAMIC`) com `SHT_RELA` e `DT_NEEDED` validado em `recomp_tests` (`4/4` testes passando no `ctest`).
