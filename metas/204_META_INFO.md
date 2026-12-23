# Meta 204 — Decodificação do inicializador sub_4893d0

## Objetivo
Preservar o fluxo e a pilha ao levantar sub_4893d0, implementando as três formas ausentes observadas na função.

## Evidência
A comparação com objdump encontrou VMOVDDUP RIP em 0x489677, MOV byte para RIP em 0x4896EF e 0x4897FB, e VUNPCKLPD RIP em 0x48974D. O código gerado terminava antes do retorno e corrompia R14.

## Critérios
Decodificar e emitir essas formas XMM/byte, testar os endereços e a semântica, validar ambos os jogos.
