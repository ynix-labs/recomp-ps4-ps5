# Meta 299 — Leitura inválida em `0x3bfc0` no bootstrap do Limbo

## Objetivo
Investigar a falha de leitura em `guest_pc=0x3bfc0` após o import `ldiv` ser resolvido e avançar a inicialização do Limbo.

## Evidência
- Meta 298 mapeou `gfP0im5Z3g0` para `ldiv`; CTest passou 6/6.
- A execução não reportou `ldiv` como import não resolvido.
- O novo erro é a leitura de `0xffffffffddddde25` em `guest_pc=0x3bfc0`.
- A função recompilada lê um ponteiro em `0x3bfbd` e tenta despachar o alvo virtual em `[RAX+0x48]` em `0x3bfc0`.
- A execução registrou 48 destinos indiretos sem registro, incluindo `0x1a62f0` na origem `0x3bf39`.
- Os destinos decodificáveis `0x1a62f0`, `0x192200`, `0x1bb1c0`, `0x3015e0`, `0x68400`, `0x68140`, `0x1b7870` e `0x192d90` foram incluídos como seeds. `0x1baf20` não passou no preflight e ficou fora.
- Com os seeds, a falha em `0x3bfc0` desapareceu e destinos sem registro caíram de 48 para 34. O novo erro é leitura de `0x0400000100000027` em `guest_pc=0x1a62fd`, dentro do alvo `0x1a62f0`.

## Escopo
Inspecionar a cadeia de ponteiros e alvos indiretos que levam a `0x3bfc0`, semear somente destinos decodificáveis, executar o Limbo e registrar o próximo estado.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x3bfc0`.
- O número de destinos sem registro diminui e o Limbo avança até um novo estado documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
