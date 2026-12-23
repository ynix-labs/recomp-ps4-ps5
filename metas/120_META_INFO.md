# Meta 120 — HLE `qsort` com comparador guest

## Objetivo
Implementar e resolver `qsort` (`AEJdIVZTEmo`) com chamada ao comparador fornecido pelo código guest.

## Escopo
1. Ordenar elementos guest pelo tamanho configurado usando despacho de callback guest existente.
2. Mapear o NID e testar ordenação estável/determinística com comparador guest e casos vazios.
3. Fazer build completo, rodar `ctest` e medir NIDs no PS5.
