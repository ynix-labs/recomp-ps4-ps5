# Meta 107 — `CMP EAX/RAX, imm32` (`0x3D`)

## Objetivo
Lifter a forma acumuladora `CMP EAX, imm32` / `CMP RAX, sign-extended imm32` (`0x3D`), encontrada 1.061 vezes entre os desconhecidos do ELF PS5.

## Escopo
1. Decodificar o imediato de 32 bits com a largura determinada por REX.W.
2. Emitir comparação sem modificar RAX e calcular flags de subtração.
3. Testar variantes 32/64-bit, rodar `ctest` e medir o ELF PS5.
