# Meta 131 — HLE matemático `cbrt` / `cbrtf`

## Objetivo
Implementar e resolver `cbrt` (`5ZkEP3Rq7As`) e `cbrtf` (`GlelR9EEeck`) para os imports libc de raiz cúbica.

## Escopo
1. Ler argumentos em XMM0 e retornar resultados double/float em XMM0.
2. Mapear NIDs e testar negativos, zero, valores positivos e infinito.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
