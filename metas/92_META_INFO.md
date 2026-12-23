# Meta 92 — Adição de 8 bits `add r/m8, r8` e `add r8, r/m8` no Lifter

## Objetivo
Decodificar e emitir as formas de adição de 8 bits dos opcodes `0x00` e `0x02`, o byte de opcode desconhecido mais frequente em `PPSA21703/eboot.bin` segundo a Meta 91.

## Escopo
1. Suportar operandos de registrador, memória com deslocamento e endereçamento SIB já reconhecido pelo `parse_mem_operand`.
2. Preservar as regras de registradores de byte, prefixos REX e atualização de `ZF`/`SF` na emissão.
3. Adicionar testes de decodificação e emissão, rodar `ctest` e medir a cobertura em `PPSA21703/eboot.bin`.
