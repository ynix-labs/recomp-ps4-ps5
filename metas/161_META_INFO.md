# Meta 161 — HLE `wcscmp` guest

## Objetivo
Resolver `wcscmp` (NID `pNtJdE3x49E`) comparando strings wide guest de 32 bits até diferença ou NUL.

## Escopo
1. Ler code units wide guest e retornar sinal/diferença em RAX.
2. Testar igualdade, primeira diferença e string vazia.
3. Build, `ctest` e medição NIDs PS5.
