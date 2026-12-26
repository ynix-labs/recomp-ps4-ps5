# Meta 289 — Import `scePthreadAttrSetschedparam` no bootstrap do Limbo

## Objetivo
Resolver o import `DzES9hQF4f4#n#l` em `0x510FF0`, identificado como `scePthreadAttrSetschedparam`, para continuar o bootstrap do Limbo.

## Evidência
- A Meta 288 implementou `scePthreadAttrSetstacksize`; a execução passou por `0x510FE0`.
- A execução atual parou em `Unresolved import DzES9hQF4f4#n#l at 0x510FF0`.
- O catálogo público de NIDs identifica `DzES9hQF4f4` como `scePthreadAttrSetschedparam`.
- O handler e teste de prioridade passaram em CTest (6/6).
- A execução regenerada chamou `scePthreadCreate` e avançou até `scePthreadAttrDestroy` em `0x511000`.
- O processo imprimiu `terminate called without an active exception` ao encerrar; acompanhar após a Meta 290.

## Escopo
Adicionar o NID e handler HLE PS4 com validação do atributo e parâmetro, teste direcionado, CTest, regenerar e executar a única build canônica do Limbo, atualizar a documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `scePthreadAttrSetschedparam`.
- O handler e o teste direcionado passam em CTest.
- Limbo avança além de `0x510FF0` e registra o próximo estado.
- Meta e documentação consolidada são atualizadas e publicadas.
