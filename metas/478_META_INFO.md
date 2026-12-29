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

## Resultado

- `eXbUSpEaTsA` foi registrado como `scePthreadAttrSetinheritsched` no perfil Orbis PS4.
- Handler valida `0/1`, armazena no atributo opaco e tem teste para estado válido/inválido.
- Build do recompilador e CTest passaram 6/6; build canônica concluiu com `limbo: 0`.
- Runtime passou o setter e avançou a `3qxgM4ezETA#n#l` em `0x510FE8` (`scePthreadAttrSetaffinity`). Também registra uma falha paralela em thread `0x2F82D` via `scec_length_error`; sem frame.
