# Meta 387 — Registrar o destino virtual `0x2F7C0` do worker Limbo

## Objetivo

Gerar e registrar o destino virtual `0x2F7C0` chamado pelo worker guest `0x2F390`, permitindo que a execução continue além de `0x2F39B`.

## Evidência

- Com as entradas `0x195820` e `0x2F390` registradas, o runtime já alcança o worker `0x2F390`.
- A chamada indireta em `0x2F39B` falha com `guest=0x2F7C0`, `this=0x2802DD0` e vtable `0x2802DE8`.
- Não há primeiro frame confirmado.

## Critérios

- Adicionar `0x2F7C0` ao manifesto persistente de seeds do Limbo.
- Confirmar a geração e o registro do destino.
- Passar CTest, compilar uma vez a build canônica e executar o Limbo para medir o próximo bloqueio.
