# Meta 287 — Import `scePthreadAttrInit` no bootstrap do Limbo

## Objetivo
Resolver o import PS4 `nsYoNRywwNg#n#l` em `0x510FD8`, identificado como `scePthreadAttrInit`, e deixar o bootstrap avançar até o próximo estado.

## Evidência
- Depois que a Meta 286 corrigiu `SUB EAX, ESI` e as flags usadas pelo `JGE`, Limbo passou de `0x362D40`.
- O novo primeiro bloqueio é `Unresolved import nsYoNRywwNg#n#l at 0x510FD8`.
- O catálogo público de NIDs identifica `nsYoNRywwNg` como `scePthreadAttrInit`; o SDK declara `ScePthreadAttr` como handle opaco (`void*`).
- O resolver PS4 agora aponta o NID para um handler HLE que valida o ponteiro de saída, cria um bloco opaco zerado e grava o handle.
- O teste cobre resolução do NID, saída não nula, memória zerada e erro de argumento nulo.
- CTest passou 6/6 e Limbo passou desse import; a próxima falha é `UTXzJbWhhTE#n#l` em `0x510FE0`.

## Escopo
Executar CTest; regenerar e compilar Limbo no caminho canônico; executar e registrar o próximo bloqueio, se houver; atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `scePthreadAttrInit`.
- O handler e seus testes passam em CTest.
- Limbo avança além de `0x510FD8` e o próximo estado fica registrado.
- Meta e documentação consolidada são atualizadas e publicadas.
