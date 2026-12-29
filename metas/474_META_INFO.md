# Meta 474 — Resolver `sceGnmSubmitDone` do Limbo

## Objetivo

Mapear o NID `yvZ73uQUqrk` no perfil Orbis PS4 e concluir o ciclo HLE de submissão GNM depois do submit+flip do Limbo.

## Medição

- A Meta 473 registrou `sceGnmSubmitAndFlipCommandBuffers`; runtime chamou o handler com resultado 0 e avançou além de `0x5119B8`.
- O novo bloqueio é `Unresolved import yvZ73uQUqrk#f#f` em `0x511A10`.
- O NID corresponde a `sceGnmSubmitDone`, etapa final de notificação do submit no driver GNM.

## Critérios

- Registrar o NID no perfil Orbis PS4 e fornecer handler coerente com o estado GNM do runtime.
- Adicionar regressão do resolver/handler e passar CTest 6/6.
- Recompilar a build canônica e executar Limbo; medir o próximo bloqueio e confirmar submits/flips.
- Atualizar docs e publicar antes da próxima meta.
