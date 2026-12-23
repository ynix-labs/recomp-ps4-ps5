# Meta 07 — Info: Módulos Dinâmicos (`.prx`/`.sprx`) & Realocações ELF64

> Índice: [Metas](README.md) | Status: [07_META_STATUS](07_META_STATUS.md) | Docs: [Arquitetura](../docs/ARCHITECTURE.md)

## Objetivo
Adicionar suporte no `loader`, `lifter` e `emitter` para carregar módulos dinâmicos do PS4 (`.prx` / `.sprx` / `ET_SCE_DYNAMIC`), processar tabelas de realocação `SHT_RELA` / `PT_SCE_RELA` e resolver chamadas entre `eboot.bin` e módulos carregados via PLT/GOT.

## Escopo Planejado
- Parser de entradas `PT_DYNAMIC` e `SHT_RELA` (`R_X86_64_RELATIVE`, `R_X86_64_JUMP_SLOT`, `R_X86_64_GLOB_DAT`) no `BinaryLoader`.
- Suporte a carregamento multi-módulo no `X86Lifter` e `CppEmitter`.
- Testes automatizados com ELF dinâmico sintético + realocações.
