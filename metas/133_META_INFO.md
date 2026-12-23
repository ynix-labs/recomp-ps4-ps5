# Meta 133 — HLE seguro `sprintf_s`

## Objetivo
Implementar e resolver `sprintf_s` (`xEszJVGpybs`) usando o formatador guest e o limite de destino informado.

## Escopo
1. Escrever saída terminada em NUL quando couber e limpar o destino/retornar erro quando houver truncamento.
2. Mapear o NID e testar saída normal e insuficiência de capacidade.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
