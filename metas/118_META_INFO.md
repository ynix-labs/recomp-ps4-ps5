# Meta 118 — HLE `bcmp`

## Objetivo
Implementar e resolver `bcmp` (`5TjaJwkLWxE`), comparação de regiões de memória usada pelo runtime C no ELF PS5.

## Escopo
1. Comparar exatamente os primeiros `n` bytes e retornar zero quando iguais, diferente de zero caso contrário.
2. Mapear o NID e testar igualdade, diferença e tamanho zero.
3. Fazer build completo, rodar `ctest` e medir NIDs no PS5.
