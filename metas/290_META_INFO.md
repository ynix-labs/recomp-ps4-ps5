# Meta 290 — Import `scePthreadAttrDestroy` no bootstrap do Limbo

## Objetivo
Resolver o import `62KCwEMmzcM#n#l` em `0x511000`, identificado como `scePthreadAttrDestroy`, e continuar o bootstrap do Limbo.

## Evidência
- A Meta 289 adicionou `scePthreadAttrSetschedparam`; a execução passou do import em `0x510FF0` e chamou `scePthreadCreate`.
- O novo bloqueio é `Unresolved import 62KCwEMmzcM#n#l at 0x511000`.
- O catálogo público de NIDs identifica `62KCwEMmzcM` como `scePthreadAttrDestroy`.
- Após o resumo do runtime, o processo também imprimiu `terminate called without an active exception`; investigar se persiste depois de resolver o import.
- CTest completo passou 6/6; o NID foi resolvido e a execução chamou `scePthreadCreate` seis vezes.
- O bloqueio seguinte foi uma leitura inválida em `guest_pc=0x7f0ce`, junto com 12 alvos indiretos não registrados; registrado na Meta 291.

## Escopo
Adicionar NID e handler HLE PS4 para liberar o atributo e zerar seu handle, teste direcionado, CTest, regenerar e executar a única build canônica do Limbo, atualizar a documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `scePthreadAttrDestroy`.
- O handler e o teste direcionado passam em CTest.
- Limbo avança além de `0x511000` e registra o próximo estado e encerramento.
- Meta e documentação consolidada são atualizadas e publicadas.
