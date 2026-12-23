# Meta 121 — HLEs matemáticos `__isnan` / `__isinf`

## Objetivo
Implementar os predicados de ponto flutuante `__isnan` (`GfxAp9Xyiqs`), `__isinff` (`rDMyAf1Jhug`), `__isinf` (`V02oFv+-JzA`) e `__isnanf` (`lA94ZgT+vMM`) importados de libc.

## Escopo
1. Avaliar argumentos float/double segundo a ABI XMM e retornar inteiro guest 0/1.
2. Mapear NIDs e testar valores finitos, infinitos e NaN em ambas as precisões.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
