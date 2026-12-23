# Meta 126 — HLE `memccpy`

## Objetivo
Implementar e resolver `memccpy` (`MEmOxq+imm4`), copiando bytes até o limite ou até encontrar o byte sentinela.

## Escopo
1. Copiar no máximo `n` bytes e retornar o byte posterior ao sentinela copiado, ou nulo se não encontrado.
2. Mapear o NID e testar sentinela encontrado/ausente e limite zero.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
