# Meta 258 — Retorno nulo no PS4 e escrita inválida PS5

- **PS4:** rastrear por que `sub_7a1c40` retorna nulo antes de `dec dword ptr [rax-0x73]` em `sub_127ae70` (`0x127B0F1`), corrigindo a causa no caminho de alocação.
- **PS5:** localizar a instrução guest correspondente à escrita inválida em `0xffffffff2c4800c8` dentro de `sub_7c3f20` e corrigir a origem do endereço.
- Adicionar testes para as duas causas, rodar CTest e validar os jogos em sequência nos diretórios de build já existentes.
