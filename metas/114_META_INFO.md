# Meta 114 — HLE de Atomic Fetch Add/Sub de 32 Bits

## Objetivo
Implementar os imports C `_Atomic_fetch_add_4` (`iPBqs+YUUFw`) e `_Atomic_fetch_sub_4` (`2HnmKiLmV6s`) observados no ELF PS5.

## Escopo
1. Fazer atualização atômica de 32 bits em guest memory e retornar o valor anterior.
2. Registrar os NIDs e testar soma/subtração e wraparound.
3. Rodar `ctest` e medir NIDs resolvidos no ELF PS5.
