# Meta 296 — Import `sceKernelSetEventFlag` no bootstrap do Limbo

## Objetivo
Resolver o import `IOnSvHzqu6A#n#l` em `0x511158`, identificado como `sceKernelSetEventFlag`, e avançar após criar o event flag na Meta 295.

## Evidência
- A Meta 295 implementou criação de event flag com padrão inicial; CTest passou 6/6.
- Limbo passou de `sceKernelCreateEventFlag` em `0x511148`.
- O novo bloqueio é `Unresolved import IOnSvHzqu6A#n#l at 0x511158`.
- O runtime registrou um destino indireto pendente em `0x1BA500`.
- O catálogo AeroLib PS4 resolve `IOnSvHzqu6A` como `sceKernelSetEventFlag`.

## Escopo
Implementar a atualização dos bits do event flag e o mapeamento do NID; testar criação, set e consulta do estado; executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `sceKernelSetEventFlag`.
- Handler e teste direcionado passam em CTest.
- Limbo passa pelo import em `0x511158` e registra o próximo estado.
- Meta e documentação consolidada são atualizadas e publicadas.
