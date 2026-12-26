# Meta 299 — Leitura inválida em `0x3bfc0` no bootstrap do Limbo

## Objetivo
Investigar a falha de leitura em `guest_pc=0x3bfc0` após o import `ldiv` ser resolvido e avançar a inicialização do Limbo.

## Evidência
- Meta 298 mapeou `gfP0im5Z3g0` para `ldiv`; CTest passou 6/6.
- A execução não reportou `ldiv` como import não resolvido.
- O novo erro é a leitura de `0xffffffffddddde25` em `guest_pc=0x3bfc0`.
- A função recompilada lê um ponteiro em `0x3bfbd` e tenta despachar o alvo virtual em `[RAX+0x48]` em `0x3bfc0`.
- A execução registrou 48 destinos indiretos sem registro, incluindo `0x1a62f0` na origem `0x3bf39`.

## Escopo
Inspecionar a cadeia de ponteiros e alvos indiretos que levam a `0x3bfc0`, corrigir a origem da leitura inválida, adicionar testes direcionados, executar CTest e uma geração/execução canônica do Limbo e atualizar a documentação antes de publicar.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x3bfc0`.
- Os alvos indiretos relevantes são resolvidos ou explicados com evidência.
- CTest passa e o Limbo avança até um novo estado runtime documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
