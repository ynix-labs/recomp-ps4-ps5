# Meta 476 — Completar o ciclo de vida de condition attributes

## Objetivo

Mapear a inicialização e destruição de condition attributes usados pelo Limbo.

## Medição

- A Meta 475 incluiu `0x2C6520`; runtime passou o alvo em `0x2C1D77`.
- Novo bloqueio: `Unresolved import m5-2bsNfv7s#n#l` em `0x5118E8`.
- O NID corresponde a `scePthreadCondattrInit` no perfil Orbis; não há handler correspondente no runtime atual.
- Após implementar init, o runtime avançou até `waPcxYiR3WA#n#l` em `0x5118F8`, identificado como `scePthreadCondattrDestroy`.
- Registradores observados: `rdi=0x40056448`, `rsi=0x40056880`, `rdx=1720713345`, `rcx=1`, `r8=8`, `r9=0x42037312`.

## Critérios

- Registrar os NIDs `m5-2bsNfv7s` e `waPcxYiR3WA` no perfil Orbis PS4 e implementar inicialização/liberação compatíveis com o atributo opaco do runtime.
- Adicionar regressão do resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, rodar Limbo e medir o próximo bloqueio e o estado de submit/flip/frame.
- Atualizar docs e publicar antes da próxima meta.

## Resultado

- Os NIDs `m5-2bsNfv7s` e `waPcxYiR3WA` foram mapeados para init/destroy de condition attributes opacos.
- Os handlers alocam/liberam o atributo do runtime; teste inclui caminho válido e ponteiro nulo.
- Build do recompilador e CTest passaram 6/6; build canônica `limbo: 0`.
- Runtime passou init/destroy, não repetiu a falha da thread em `scec_length_error` e avançou ao import `-Wreprtu0Qs` em `0x511AD8` (`scePthreadAttrSetdetachstate`).
