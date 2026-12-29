# Meta 426 — Registrar o destino vtable `0x2F45D0` da chamada em `0x29DB1`

## Objetivo

Registrar no manifesto do Limbo o destino guest observado no bloqueio atual e medir até onde a execução avança.

## Evidências

- A build canônica regenerada após as Metas 424–425 passou pelo alvo `0x37A1F0` e pela instrução `VPUNPCKHDQ` em `0x37A24C`.
- O runtime parou em `Unresolved CallMemDisp at 0x29DB1`, com `this=0x280E460`, vtable `0x4F0F10` e destino guest `0x2F45D0`.
- O preflight desse destino identificou 12 instruções incompletas; o primeiro ponto é `0x38AF90`.

## Critérios

- Registrar `0x2F45D0` no manifesto cumulativo e teste de encaminhamento de seeds.
- Rodar o teste direcionado de `tools` e preflight do destino no ELF real.
- Registrar o resultado sem alegar progresso gráfico não observado; atualizar documentação e publicar no GitHub.

## Limite

O registro do alvo só permite explorá-lo na regeneração seguinte. Não comprova submit GNM, flip ou primeiro frame.
