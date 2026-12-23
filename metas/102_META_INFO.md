# Meta 102 — `MOVSXD` (`REX.W + 0x63`) no Lifter

## Objetivo
Decodificar e emitir `MOVSXD r64, r/m32` (`REX.W + 0x63`) observado 567 vezes entre os desconhecidos iniciados por `0x48` em `PPSA21703/eboot.bin`.

## Escopo
1. Suportar operandos de registrador, memória, SIB e deslocamentos conforme o decodificador atual.
2. Emitir extensão de sinal de 32 para 64 bits sem alterar flags.
3. Testar formas de registrador e memória, rodar `ctest` e medir novamente o ELF PS5.
