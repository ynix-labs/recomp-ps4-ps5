# Meta 293 — Import `vsprintf` no bootstrap do Limbo

## Objetivo
Resolver o import `jbz9I9vkqkk#o#n` em `0x510DF0`, identificado como `vsprintf`, e continuar o bootstrap do Limbo.

## Evidência
- A Meta 292 adicionou `XOR r32, r/m32` com SIB; CTest passou 6/6.
- Limbo passou da leitura inválida em `0x17bf47` e zerou os destinos indiretos pendentes.
- A execução agora para em `Unresolved import jbz9I9vkqkk#o#n at 0x510DF0`.
- O catálogo AeroLib PS4 resolve o NID `jbz9I9vkqkk` para `vsprintf`.
- O handler usa a leitura de `va_list` existente, escreve a string resultante e o terminador NUL; teste com `%d:%s` passou.
- CTest passou 6/6; o runtime avançou além do import e parou na leitura inválida em `0x1a8f00`, registrada na Meta 294.

## Escopo
Adicionar o NID e handler HLE compatível com a convenção variádica usada pelo runtime, validar o formato e destino com teste direcionado, executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `vsprintf`.
- O handler e teste direcionado passam em CTest.
- Limbo avança além de `0x510DF0` e registra o próximo estado.
- Meta e documentação consolidada são atualizadas e publicadas.
