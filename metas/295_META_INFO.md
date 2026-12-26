# Meta 295 — Import `sceKernelCreateEventFlag` no bootstrap do Limbo

## Objetivo
Resolver o import `BpFoboUJoZU#n#l` em `0x511148`, identificado como `sceKernelCreateEventFlag`, e avançar o bootstrap do Limbo.

## Evidência
- A Meta 294 incluiu os cinco destinos indiretos únicos observados.
- A leitura inválida em `guest_pc=0x1a8f00` desapareceu; os destinos pendentes caíram de seis para um.
- O único alvo restante é `0x1936E0`, chamado a partir de `0x192D76`.
- A execução agora para em `Unresolved import BpFoboUJoZU#n#l at 0x511148`.
- O catálogo AeroLib PS4 resolve `BpFoboUJoZU` como `sceKernelCreateEventFlag`.
- CTest passou 6/6; o handler gravou um handle válido e preservou o padrão inicial. Limbo passou de `0x511148` e agora para em `sceKernelSetEventFlag` em `0x511158`.

## Escopo
Adicionar o NID e implementar o contrato de criação de event flag usado pelo jogo, cobrindo criação, estado inicial e argumentos em teste; executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `sceKernelCreateEventFlag`.
- Handler e teste direcionado passam em CTest.
- Limbo avança além de `0x511148` e registra o próximo estado.
- Meta e documentação consolidada são atualizadas e publicadas.
