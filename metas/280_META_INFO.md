# Meta 280 — Estado do objeto na chamada virtual `0x192D26` do Limbo

## Objetivo
Encontrar por que `sub_192d00` executa `call [rax+0x10]` em `0x192D26` com alvos `0xBE388B00268C8305`, `0x0` e `0x1`, corrigir a causa e fazer o bootstrap avançar.

## Evidência inicial
- O aviso da Meta 279 identifica `source=0x192D26` para os três alvos.
- Antes da chamada, o código recompilado lê `RAX = mem.read64(RDI)` e depois `target = mem.read64(RAX + 16)`.
- A execução atual registra HLE=190, 0 syscalls desconhecidas e 3 alvos indiretos sem registro; ainda não há primeiro frame.

## Escopo
Rastrear os valores guest de `RDI`, `[RDI]` e `[[RDI]+16]`, conferir o estado construído por `sub_195460` e os dados/relocações envolvidos. Corrigir somente a causa demonstrada e manter um build do Limbo.

## Critério de conclusão
Teste direcionado da causa corrigida, CTest 6/6, regeneração e compilação do Limbo, execução real com avanço além do bloqueio `0x192D26`, atualização da documentação e publicação no GitHub.
