# Meta 123 — HLE `memmove`

## Objetivo
Implementar e resolver `memmove` (`+P6FRGH4LfA`) com cópia correta quando origem e destino se sobrepõem.

## Escopo
1. Preservar a semântica de `memmove` para sobreposição à frente e atrás e tamanho zero.
2. Mapear o NID e testar as direções de sobreposição.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
