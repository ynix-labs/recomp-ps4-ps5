# Meta 291 — Destinos indiretos e leitura inválida no bootstrap do Limbo

## Objetivo
Investigar e corrigir o avanço interrompido em `guest_pc=0x7f0ce`, após a execução chamar `scePthreadCreate` seis vezes, e registrar os 12 destinos indiretos não compilados.

## Evidência
- A Meta 290 resolveu `scePthreadAttrDestroy`; CTest passou 6/6 e Limbo avançou além de `0x511000`.
- A execução registrou 12 alvos indiretos: `0x69216`, `0x2FB80`, `0x307F0`, `0x30670`, `0x2C370`, `0x73070`, `0x730A0`, `0x73080`, `0x2C600`, `0x2C440` e `0x2C260` (alguns destinos se repetem em chamadas distintas).
- O runtime encerrou com leitura inválida `0xffffffffa87d8e0d` em `guest_pc=0x7f0ce`; após o resumo, imprimiu `terminate called without an active exception`.

## Escopo
Confirmar instrução e registradores em `0x7f0ce`, registrar destinos indiretos observados, corrigir a causa da leitura inválida, adicionar teste direcionado, executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- A leitura inválida e as chamadas indiretas têm causa identificada e tratamento validado.
- CTest passa e a execução avança além de `0x7f0ce`.
- Meta e documentação consolidada estão atualizadas e publicadas.
