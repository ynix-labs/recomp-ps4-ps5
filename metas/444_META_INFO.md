# Meta 444 — Diagnosticar os destinos da vtable `0x503090` em uma execução

## Objetivo

Ao encontrar uma chamada vtable sem destino registrado, emitir uma linha compacta com os slots legíveis da tabela em memória, permitindo selecionar vários alvos reais sem uma build por slot.

## Evidência

- O runtime repetiu chamadas na vtable `0x503090` e avançou por alvos individuais registrados nas Metas 433–443.
- A Meta 443 avançou até `0x1A458D → 0x1BD7C0`, com o mesmo `this=0x16A42D0` e vtable `0x503090`.
- Sem a leitura da tabela relocada em memória, cada destino exige nova seed e uma recompilação extensa.

## Critérios

- Incluir no diagnóstico apenas slots legíveis e valores não nulos, com limite de saída.
- Testar a formatação e a leitura segura de memória, além do código emitido.
- Adicionar ao manifesto apenas destinos confirmados como código executável.
- Rodar testes, build canônica e Limbo; documentar o próximo bloqueio e publicar a meta antes do push.

## Resultado

O diagnóstico foi integrado e a build canônica passou. A partir dos slots medidos, 12 destinos novos e `0x1BD7C0` foram validados e semeados. O runtime ultrapassou `0x1BD7C0` e avançou a `0x1A45AB → 0x1BCED0`, slot `+0x80`; sem submit GNM, flip ou frame.
