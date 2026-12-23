# Meta 159 — HLE `strtod`

## Objetivo
Resolver `strtod` (NID `2vDqwBlpF-o`) convertendo string guest em `double` com end pointer opcional.

## Escopo
1. Ler C string guest limitada e converter com semântica `strtod`.
2. Retornar o valor em XMM0 e gravar o endereço final guest opcional.
3. Testar decimal/expoente e ausência de conversão; build, `ctest` e cobertura PS5.
