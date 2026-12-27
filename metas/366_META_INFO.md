# Meta 366 — Identificar e resolver o import Limbo `f7KBOafysXo#A#B`

## Objetivo

Identificar o contexto (módulo/biblioteca) e a função correspondente ao import `f7KBOafysXo#A#B`, observado no slot guest `0x628790`, e implementar a resolução correta necessária ao bootstrap.

## Evidência

- A build canônica do Limbo concluiu com código 0 após a Meta 365.
- O runtime passou pelo salto guest `0x5C8E2B` para `0x5C8E68`.
- A execução seguinte falhou em `Unresolved import f7KBOafysXo#A#B at 0x628790`.
- O resumo registrou `HLE=0`, zero syscalls desconhecidas e zero alvos indiretos sem registro.

## Escopo

Rastrear o registro dinâmico do slot e seus metadados ELF/PRX, resolver o NID para nome/contexto usando as referências disponíveis e validar a chamada. Se o símbolo for uma função real necessária ao bootstrap, adicionar implementação HLE com teste unitário; se pertencer a módulo estaticamente vinculado, preservar o export e corrigir a ligação em vez de criar stub.

## Critérios de conclusão

- O módulo, biblioteca e semântica do símbolo estão identificados com evidência do ELF/PRX ou referência técnica local.
- A resolução implementada corresponde à semântica real e tem teste de regressão.
- CTest passa 6/6, a build canônica do Limbo termina com código 0 e o runtime ultrapassa este import ou registra claramente o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
