# Meta 258 — `CMPXCHG16B` RIP-relative no PS4 e `AND RAX, imm32` no PS5

- **PS4:** implementar `lock cmpxchg16b` com endereço RIP-relative, que estava desconhecido em `0x127B144` e causava desvio incorreto em `sub_127ae70`.
- **PS5:** decodificar `AND RAX, imm32` em `0x7C4EE0` dentro de `sub_7c3f20`, preservando os limites das instruções seguintes e removendo o endereço inválido em `0xffffffff2c4800c8`.
- Adicionar testes para as duas causas, rodar CTest e validar os jogos em sequência nos diretórios de build já existentes.
