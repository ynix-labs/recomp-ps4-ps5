# Meta 160 — HLE `wcslen` guest

## Objetivo
Resolver `wcslen` (NID `WkkeywLJcgU`) contando elementos `wchar_t` de 32 bits em string guest até NUL.

## Escopo
1. Ler unidades wide guest alinhadas de 4 bytes e retornar contagem em RAX.
2. Testar string vazia e string de múltiplos code units.
3. Build, `ctest` e cobertura PS5.
