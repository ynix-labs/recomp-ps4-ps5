# Meta 25 — Info: Semântica de 32 bits (*Zero-Extension*) & Flags `CF` no Lifter

> Índice: [Metas](README.md) | Status: [25_META_STATUS](25_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Garantir fidelidade à arquitetura x86-64 quando instruções operam em registradores de 32 bits sem prefixo `REX.W` (como `mov eax, ecx`, `add eax, imm32`, `xor eax, eax`), zerando os 32 bits superiores do registrador de 64 bits (*zero-extension*), além de atualizar a flag `ctx.cf` em comparações (`cmp`) e desvios sem sinal (`jb`/`ja`).

## Escopo Planejado
- Campo `bool is_64bit = true` em `DecodedInsn` (`include/lifter/types/decoded_insn.hpp`).
- Atualização de `ctx.cf` em `CmpRegImm32` / `CmpRegReg` e suporte a `jb`/`jae`/`jbe`/`ja`.
- Testes unitários no `recomp_tests` validando *zero-extension* e desvios sem sinal.
