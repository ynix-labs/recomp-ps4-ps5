# Meta 137 — HLEs matemáticos `fabs` / `floor` / `ceil`

## Objetivo
Implementar versões float e double de `fabs`, `floor` e `ceil` para seus NIDs libc.

## Escopo
1. Ler e retornar os valores XMM0 com precisão adequada.
2. Mapear NIDs e testar sinal, arredondamento e conversão float/double.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
