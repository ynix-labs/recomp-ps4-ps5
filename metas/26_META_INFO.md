# Meta 26 — Info: Suporte a `movzx` / `movsx` & Extensões de Sinal/Zero no Lifter

> Índice: [Metas](README.md) | Status: [26_META_STATUS](26_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Adicionar decodificação e emissão C++20 para `movzx` (`0x0F 0xB6` / `0x0F 0xB7`) e `movsx`/`movsxd` (`0x0F 0xBE` / `0x0F 0xBF` / `0x63`), essenciais para conversões de tipos inteiros de 8/16/32 bits em código C/C++ compilado para PS4.

## Escopo Planejado
- Novos enums `OpKind::MovzxRegReg` e `OpKind::MovsxRegReg` em `include/lifter/enums/op_kind.hpp`.
- Decodificação em `X86Lifter` e emissão com máscara/extensão de sinal exata em `CppEmitter`.
- Testes automatizados no `recomp_tests`.
