# Meta 106 — `OR r/m8, r8` e `OR r8, r/m8` (`0x08`/`0x0A`)

## Objetivo
Implementar as formas byte de OR (`0x08` e `0x0A`), cujo opcode `0x08` aparece 1.287 vezes entre as instruções desconhecidas de `PPSA21703/eboot.bin`.

## Escopo
1. Decodificar formas registrador, memória e SIB, preservando semântica de high-byte registers quando não há REX.
2. Emitir OR byte e as flags `ZF`/`SF`/`CF`/`OF`.
3. Testar decode/emissão, rodar `ctest` e medir novamente o ELF PS5.
