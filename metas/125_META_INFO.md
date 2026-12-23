# Meta 125 — HLE seguro `memset_s`

## Objetivo
Implementar e resolver `memset_s` (`h8GwqPFbu6I`) com tamanho máximo validado e escrita garantida em memória guest.

## Escopo
1. Aplicar os limites de destino e contagem, retornar `EINVAL`/`ERANGE` para violações e zerar a região permitida em caso de contagem excessiva.
2. Mapear NID e testar preenchimento, truncamento seguro e tamanho zero.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
