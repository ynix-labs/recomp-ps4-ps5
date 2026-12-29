# Meta 476 — Resolver `scePthreadCondattrInit` do Limbo

## Objetivo

Mapear o NID `m5-2bsNfv7s` e inicializar atributos de condition variable usados pelo Limbo.

## Medição

- A Meta 475 incluiu `0x2C6520`; runtime passou o alvo em `0x2C1D77`.
- Novo bloqueio: `Unresolved import m5-2bsNfv7s#n#l` em `0x5118E8`.
- O NID corresponde a `scePthreadCondattrInit` no perfil Orbis; não há handler correspondente no runtime atual.
- Registradores observados: `rdi=0x40056448`, `rsi=0x40056880`, `rdx=1720713345`, `rcx=1`, `r8=8`, `r9=0x42037312`.

## Critérios

- Registrar o NID no perfil Orbis PS4 e implementar a inicialização compatível com o tipo de atributo do runtime.
- Adicionar regressão do resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, rodar Limbo e medir o próximo bloqueio e o estado de submit/flip/frame.
- Atualizar docs e publicar antes da próxima meta.
