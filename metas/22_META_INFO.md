# Meta 22 — Info: Endereçamento de Pilha (`lea [rsp/rbp+disp]`) & Próximos Passos do Lifter

> Índice: [Metas](README.md) | Status: [22_META_STATUS](22_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md)

## Objetivo
Expandir o `X86Lifter` e o `CppEmitter` com suporte a `lea r64, [rsp/rbp + disp8/disp32]` (muito usado para passar ponteiros de variáveis locais na pilha para funções do Orbis OS) e operações de 32 bits com *zero-extension* automática.

## Escopo Planejado
- Novo enum `OpKind::LeaRegBaseDisp` em `include/lifter/enums/op_kind.hpp`.
- Decodificação de `0x8D` para `[rsp/rbp + disp8/disp32]` no `X86Lifter`.
- Emissão C++20 correspondente e testes unitários no `recomp_tests`.
