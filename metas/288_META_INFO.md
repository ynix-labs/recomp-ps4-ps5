# Meta 288 — Import `scePthreadAttrSetstacksize` no bootstrap do Limbo

## Objetivo
Resolver o import `UTXzJbWhhTE#n#l` em `0x510FE0`, identificado como `scePthreadAttrSetstacksize`, e continuar o bootstrap do Limbo.

## Evidência
- A Meta 287 tratou `scePthreadAttrInit`; Limbo passou do import em `0x510FD8`.
- O novo bloqueio é `Unresolved import UTXzJbWhhTE#n#l at 0x510FE0`.
- O NID `UTXzJbWhhTE` corresponde a `scePthreadAttrSetstacksize`.
- O handler recebe o endereço do handle opaco em `RDI` e o tamanho em `RSI`; valida handle e tamanho mínimo, grava o campo e retorna o código de erro apropriado.
- O teste verifica resolução do NID, armazenamento de `0x100000`, e rejeição de tamanho inferior a `0x4000` sem alterar o valor já armazenado.

## Escopo
Executar CTest; regenerar e compilar Limbo no caminho canônico; executar e registrar o próximo bloqueio, se houver; atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- O NID resolve para `scePthreadAttrSetstacksize`.
- O handler e teste direcionado passam em CTest.
- Limbo avança além de `0x510FE0` e registra o próximo estado.
- Meta e documentação consolidada são atualizadas e publicadas.
