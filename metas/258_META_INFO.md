# Meta 258 — Operação atômica RIP-relative no PS4 e escrita inválida PS5

- **PS4:** implementar `lock cmpxchg16b` com endereço RIP-relative, que estava desconhecido em `0x127B144` e causava desvio incorreto em `sub_127ae70`.
- **PS5:** localizar a instrução guest correspondente à escrita inválida em `0xffffffff2c4800c8` dentro de `sub_7c3f20` e corrigir a origem do endereço.
- Adicionar testes para as duas causas, rodar CTest e validar os jogos em sequência nos diretórios de build já existentes.
