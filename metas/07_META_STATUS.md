# Meta 07 — Status: Módulos Dinâmicos (`.prx`/`.sprx`) & Realocações ELF64

> Info: [07_META_INFO](07_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar estruturas `Elf64_Rela` e `Elf64_Dyn` em `include/loader/elf64.hpp`.
- [ ] Implementar processamento de realocações e stubs PLT no `BinaryLoader`.
- [ ] Integrar resolução de módulos `.prx` no `CppEmitter`.
- [ ] Adicionar testes de realocação e multi-módulo em `test_recomp`.
