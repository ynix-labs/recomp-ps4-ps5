# Meta 348 — Rastrear a leitura inválida em `0x318c5`

## Objetivo
Localizar por que `sub_31880` tenta ler o slot de vtable `+0x60` a partir do ponteiro guest `0xffffffffdddddddd` em `guest_pc=0x318c5`, e corrigir a causa raiz.

## Evidência inicial
- A Meta 347 adicionou `0x2f4340`; a execução passou a não registrar alvos indiretos pendentes no resumo.
- O runtime então relatou leitura inválida em `guest_pc=0x318c5`, endereço `0xffffffffddddde3d`.
- O código recompilado em `sub_31880` lê um ponteiro do global `0x516e28` e depois acessa `pointer + 0x60` para uma chamada vtable.
- `0xffffffffddddde3d - 0x60 = 0xffffffffdddddddd`; a origem e o momento em que esse valor entra no objeto ainda não foram identificados.

## Escopo
Rastrear a escrita/leitura que introduz o ponteiro envenenado, distinguir falha de ABI/lifter, HLE ou ciclo de vida do objeto e corrigir somente a causa demonstrada. Validar com teste direcionado, CTest, build canônica e nova execução do Limbo.

## Critérios de conclusão
- A origem do valor `0xffffffffdddddddd` está demonstrada por evidência de execução ou código.
- A causa é corrigida e coberta por teste quando aplicável.
- Build, CTest e execução medidos; atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
