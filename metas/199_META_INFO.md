# Meta 199 — Pilha de chamadas convidadas

## Objetivo
Preservar o endereço de retorno na pilha convidada durante chamadas recompiladas diretas e indiretas.

## Evidência inicial
- No PS5, a execução chega ao printf e falha ao ler um argumento fora da memória mapeada.
- No PS4, a inicialização termina com chamadas indiretas não registradas.
- O emissor chama funções C++ sem colocar o endereço de retorno na pilha convidada. O modelo de argumentos variádicos espera esse endereço.

## Critérios
- Modelar o endereço de retorno nas chamadas resolvidas e restaurar a pilha ao retornar.
- Preservar a semântica dos saltos de cauda.
- Testar chamadas diretas e indiretas, executar ctest e validar os dois builds.
- Registrar os resultados de execução de cada jogo.

> Meta criada antes da implementação e do próximo push.
