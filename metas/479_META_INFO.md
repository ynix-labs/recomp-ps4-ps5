# Meta 479 — Resolver `scePthreadAttrSetaffinity` do Limbo

## Objetivo

Mapear o NID `3qxgM4ezETA` e armazenar a afinidade no atributo de thread sem acessar endereço guest inválido.

## Medição

- A Meta 478 resolveu `scePthreadAttrSetinheritsched`; runtime passou o setter.
- Novo bloqueio: `Unresolved import 3qxgM4ezETA#n#l` em `0x510FE8`.
- O NID corresponde a `scePthreadAttrSetaffinity`.
- Estado observado: `rdi=0x40056360`, `rsi=0x63`, `rdx=0x40056880`, `rcx=0x42031696`, `r8=0x3DCD44`, `r9=0x42037312`.
- Em paralelo, thread `0x2F82D` falha ao chamar `scec_length_error`; registrar se o erro some ou persiste após o novo handler.

## Critérios

- Confirmar assinatura/forma dos argumentos e implementar validação segura da afinidade.
- Adicionar regressão de resolver/handler e passar CTest 6/6.
- Regenerar a build canônica, executar Limbo e registrar o próximo import e o sintoma da thread.
- Atualizar docs e publicar antes da próxima meta.

## Resultado

- `3qxgM4ezETA` foi registrado como `scePthreadAttrSetaffinity`; o runtime passa a máscara guest `0x63`.
- A máscara é validada como valor escalar não nulo dentro de sete CPUs Orbis e armazenada no atributo opaco; teste verifica `0x63` e rejeita `0x80`.
- Build do recompilador e CTest passaram 6/6; build canônica `limbo: 0`.
- Runtime avançou ao NID `4+h9EzwKF4I` em `0x511AE8` (`scePthreadAttrSetschedpolicy`). A falha paralela da thread `0x2F82D` não se reproduziu nesta execução.
