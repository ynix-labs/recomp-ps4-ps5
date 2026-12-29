# Meta 477 — Resolver `scePthreadAttrSetdetachstate` do Limbo

## Objetivo

Mapear `-Wreprtu0Qs` no perfil Orbis e armazenar o estado detached no atributo de thread criado pelo runtime.

## Medição

- A Meta 476 completou init/destroy de condition attributes; runtime passou as chamadas e a thread deixou de falhar em `scec_length_error`.
- Novo bloqueio: `Unresolved import -Wreprtu0Qs#n#l` em `0x511AD8`.
- O NID corresponde a `scePthreadAttrSetdetachstate`.
- Estado observado: `rdi=0x40056360`, `rsi=0`, `rdx=0x40056880`, `rcx=0x42031696`, `r8=0x3DCD44`, `r9=0x42037312`.

## Critérios

- Registrar o NID e implementar detach state com validação do atributo e dos valores joinable/detached.
- Adicionar regressão de resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, executar Limbo e medir o próximo bloqueio e estado de vídeo.
- Atualizar docs e publicar antes da próxima meta.
