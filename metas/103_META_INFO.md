# Meta 103 — `CMP r/m64, r64` (`REX.W + 0x39`) no Lifter

## Objetivo
Decodificar e emitir `CMP r/m64, r64` (`REX.W + 0x39`), segundo padrão mais frequente após `0x48` entre os desconhecidos do ELF PS5 (281 ocorrências).

## Escopo
1. Suportar operandos de registrador, memória e SIB com endereçamento existente.
2. Atualizar flags de comparação sem escrever o operando destino.
3. Testar formas de registrador/memória, rodar `ctest` e medir novamente o ELF PS5.
