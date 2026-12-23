# Meta 02 — Info: Lifter x86-64, CFG Multi-Função & Emissor C++20

> Índice: [Metas](README.md) | Status: [02_META_STATUS](02_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Evoluir o *lifter* x86-64 de função única linear para descoberta multi-função (*BFS* via `call rel32`), ampliar a cobertura de instruções System V AMD64 e integrar o pipeline completo `PKG -> ELF -> C++20`.

## Escopo Planejado
- Descoberta recursiva de funções (`X86Lifter::lift_program`).
- Suporte a `lea r64, [rip+disp32]`, acessos `[rsp/rbp + disp]` com SIB, `test` e saltos curtos (`rel8`).
- Emissão de projeto C++20 e `CMakeLists.txt` pronto para vincular ao `runtime`.
- Comando `--pkg-recomp` na CLI `ps4recomp`.
