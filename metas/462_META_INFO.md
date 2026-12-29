# Meta 462 — Suportar o opcode byte-imediato `0x82`

## Objetivo

Implementar a forma `0x82` do grupo 1 com imediato de 8 bits, cobrindo registradores e memória.

## Evidência

- Os testes da meta validaram o alias `0x82` como operação byte-imediata do grupo 1, com tamanho de 3 bytes e fallthrough correto.
- A associação anterior de `0x82` ao endereço `0x21EA42` estava incorreta: a Meta 463 confirmou que esse byte pertence ao deslocamento de um `JNE`, após o decoder consumir `TEST AX, imm16` com tamanho errado.
- A implementação geral de `0x82` permanece válida e coberta por testes independentes.

## Critérios

- Decodificar `0x82` com imediato byte e comprimento correto para formas register/memory.
- Preservar as operações do grupo 1 (`ADD`, `OR`, `ADC`, `SBB`, `AND`, `SUB`, `XOR`, `CMP`).
- CTest completo passa 6/6; tools passa 14/14.
