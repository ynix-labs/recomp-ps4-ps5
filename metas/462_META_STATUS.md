# Status — Meta 462

## Estado: Concluída (100%)

- [x] Implementar `0x82` como forma byte-imediata do grupo 1.
- [x] Cobrir formas register/memory, imediato e comprimento com testes unitários.
- [x] CTest passou 6/6 e tools passou 14/14 na validação da implementação.
- [x] Corrigir o registro histórico: `0x21EA42` era parte do deslocamento de um `JNE`, não o início de `0x82`.

## Resultado

- O suporte geral ao opcode `0x82` foi implementado e testado.
- A leitura inválida em `0x21EA45` tinha outra causa: `TEST AX, imm16` em `0x21EA3C` era decodificado como `TEST EAX, imm32`, deslocando o `JNE` seguinte. Essa causa está sendo corrigida na Meta 463.
