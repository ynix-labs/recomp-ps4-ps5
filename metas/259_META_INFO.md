# Meta 259 — Falha de ponteiro no PS4 e escrita inválida no PS5

- **PS4:** encontrar e corrigir a origem do ponteiro nulo em `sub_239a5b0`. O runtime ainda tenta ler `0x312E6F19` em `0x239A64F`; GDB registrou `strcmp(0x533A160, 0)` no caminho.
- **PS5:** corrigir a instrução CMOVcc com fonte em memória em `sub_7c1f40`, caminho do alocador que antecede a escrita inválida de `sub_489e60` em `0xC9634804C183083A`. O scanner de fluxo encontrou CMOVNE não tratado em `0x7C20E8`; implementar e testar a leitura condicional sem perder os limites da instrução.
- **PS4:** encontrar a origem de `RSI=0` na chamada a `strcmp` que antecede a leitura inválida em `0x312E6F19`; seguir os argumentos até o campo/container que produziu o ponteiro nulo.
- Adicionar testes para as causas, rodar CTest e validar os runtimes PS4 e PS5 em sequência nos diretórios de build existentes.
