# Meta 116 — HLE de busca `strchr` / `strrchr` / `memchr`

## Objetivo
Resolver três NIDs de busca de bytes/string usados pelo runtime C do ELF PS5: `strchr` (`ob5xAW4ln-0`), `strrchr` (`9yDWMxEFdJU`) e `memchr` (`8u8lPzUEq+U`).

## Escopo
1. Implementar busca com semântica C correta, incluindo o NUL para `strchr`/`strrchr` e limite explícito para `memchr`.
2. Registrar NIDs e testar encontrados, ausentes e limites.
3. Fazer build completo, rodar `ctest` e medir NIDs no PS5.
