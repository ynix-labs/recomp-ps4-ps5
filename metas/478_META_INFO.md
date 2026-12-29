# Meta 478 — Resolver `scePthreadAttrSetinheritsched` do Limbo

## Objetivo

Mapear `eXbUSpEaTsA` e armazenar a política de herança de escalonamento em `ScePthreadAttr`.

## Medição

- A Meta 477 resolveu `scePthreadAttrSetdetachstate`; runtime passou esse setter.
- Novo bloqueio: `Unresolved import eXbUSpEaTsA#n#l` em `0x511AE0`.
- O NID corresponde a `scePthreadAttrSetinheritsched` no perfil Orbis.
- Estado observado: `rdi=0x40056360`, `rsi=0`, `rdx=0x40056880`, `rcx=0x42031696`, `r8=0x3DCD44`, `r9=0x42037312`.

## Critérios

- Registrar o NID e implementar validação/armazenamento do valor `inheritsched` no atributo de thread.
- Adicionar regressão de resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, executar Limbo e medir o próximo bloqueio e estado de vídeo.
- Atualizar docs e publicar antes da próxima meta.
