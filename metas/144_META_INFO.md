# Meta 144 — HLE stdio `vfprintf` com `va_list` guest

## Objetivo
Implementar e resolver `vfprintf` (`pDBDcY6uLSA`) usando o formatador existente e o VFS guest.

## Escopo
1. Ler `va_list` guest System V, formatar e gravar no handle stdio.
2. Mapear NID e testar texto, argumentos e retorno de bytes gravados.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
