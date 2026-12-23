# Meta 163 — HLE guest `strtok`

## Objetivo
Resolver `strtok` (NID `oVkZ8W8-Q8A`) com estado de continuação guest e separadores mutáveis.

## Escopo
1. Pular delimitadores iniciais, terminar token no guest e guardar próximo endereço para chamada com string nula.
2. Testar token inicial, token subsequente e fim de sequência.
3. Build, `ctest` e medição NIDs PS5.
