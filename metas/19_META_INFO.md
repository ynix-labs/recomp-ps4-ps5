# Meta 19 — Info: Chamadas `call [rip+disp32]` (GOT/PLT) & Stubs Orbis OS

> Índice: [Metas](README.md) | Status: [19_META_STATUS](19_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Permitir que o `X86Lifter` e o `CppEmitter` decodifiquem chamadas indiretas via ponteiro em memória (`FF 15 disp32` — `call qword ptr [rip+disp32]`, padrão usado pelo GOT/PLT do PS4 para funções importadas) e as conectem diretamente aos stubs do `NidResolver`.

## Escopo Planejado
- Novo enum `OpKind::CallRipRelMem` em `include/lifter/enums/op_kind.hpp`.
- Decodificação de `0xFF 0x15 disp32` no `X86Lifter` calculando `target_addr = rip + 6 + disp32`.
- Resolução via `SHT_RELA` (`R_X86_64_JUMP_SLOT` / `R_X86_64_GLOB_DAT`) + `NidResolver` no `CppEmitter`.
- Testes automatizados no `recomp_tests` validando `call [rip+disp32]` ligado a um stub Orbis HLE.
