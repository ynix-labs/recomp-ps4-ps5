# Meta 96 — ADD `r/m32/64, r32/64` em Memória no Lifter

## Objetivo
Decodificar o opcode `0x01` com destino em memória (`add r/m32/64, r32/64`), o próximo byte desconhecido mais frequente no binário PS5.

## Escopo
1. Suportar endereço base, deslocamento e SIB completo para `[mem]`.
2. Emitir a soma com largura de 32/64 bits e atualizar `ZF`, `SF` e `CF`.
3. Adicionar testes de decodificação e emissão e validar `ctest` e cobertura de `PPSA21703/eboot.bin`.
