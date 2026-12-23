# Meta 129 — HLE `strdup` com heap guest

## Objetivo
Implementar e resolver `strdup` (`g7zzzLDYGw0`) alocando e copiando a string para o heap guest.

## Escopo
1. Alocar `strlen + 1` bytes na `MemorySpace` guest e preservar o terminador NUL.
2. Mapear o NID e testar conteúdo duplicado e falha/entrada nula.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
