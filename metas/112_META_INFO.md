# Meta 112 — HLE de Formatação C `sprintf` / `snprintf`

## Objetivo
Implementar formatação de strings para os imports PS5 `sprintf` (`tcVi5SivF7Q`) e `snprintf` (`eLdDw6l0-bU`) usando argumentos variádicos conforme ABI x86-64.

## Escopo
1. Suportar especificadores inteiros, strings, caracteres, ponteiros e percent literal.
2. Respeitar limite/tamanho de destino em `snprintf` e retornar o tamanho requerido.
3. Mapear NIDs e testar saída/truncamento, rodar `ctest` e medir NIDs PS5.
