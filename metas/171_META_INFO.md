# Meta 171 — Lifter para `ADD EAX, imm32` (`05 id`)

## Objetivo
Implementar a forma curta `05 id` de `ADD EAX, imm32`, hoje ausente no decoder de PPSA21703.

## Medição inicial
- Coverage após MOVBE: 28.201 instruções desconhecidas de 458.339 examinadas (93,8471%).
- O byte `0x05` lidera as lacunas de opcode de um byte, com 1.904 ocorrências.

## Escopo
1. Decodificar `ADD EAX, imm32` e emitir resultado com zero extension e flags aritméticas.
2. Testar decode, resultado/flags emitidos e truncamento de 32 bits.
3. Build, `ctest` e coverage real PPSA21703.
