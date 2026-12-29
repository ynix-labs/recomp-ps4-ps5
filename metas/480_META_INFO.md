# Meta 480 — Resolver `scePthreadAttrSetschedpolicy` do Limbo

## Objetivo

Mapear `4+h9EzwKF4I` e guardar a política de escalonamento permitida no atributo de thread do runtime.

## Medição

- A Meta 479 implementou `scePthreadAttrSetaffinity`; o runtime passou a máscara `0x63`.
- Novo bloqueio: `Unresolved import 4+h9EzwKF4I#n#l` em `0x511AE8`.
- O NID corresponde a `scePthreadAttrSetschedpolicy` no perfil Orbis.
- Estado observado: `rdi=0x40056360`, `rsi=1`, `rdx=0x40056880`, `rcx=0x42031696`, `r8=0x3DCD44`, `r9=0x42037312`.

## Critérios

- Registrar o NID e implementar validação/armazenamento da política no atributo.
- Adicionar regressão de resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, executar Limbo e medir o próximo bloqueio e estado de vídeo.
- Atualizar docs e publicar antes da próxima meta.
