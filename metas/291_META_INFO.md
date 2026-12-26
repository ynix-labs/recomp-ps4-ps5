# Meta 291 — Destinos indiretos e leitura inválida no bootstrap do Limbo

## Objetivo
Investigar e corrigir o avanço interrompido em `guest_pc=0x7f0ce`, após a execução chamar `scePthreadCreate` seis vezes, e registrar os 12 destinos indiretos não compilados.

## Evidência
- A Meta 290 resolveu `scePthreadAttrDestroy`; CTest passou 6/6 e Limbo avançou além de `0x511000`.
- A execução registrou 12 alvos indiretos: `0x69216`, `0x2FB80`, `0x307F0`, `0x30670`, `0x2C370`, `0x73070`, `0x730A0`, `0x73080`, `0x2C600`, `0x2C440` e `0x2C260` (alguns destinos se repetem em chamadas distintas).
- O runtime encerrou com leitura inválida `0xffffffffa87d8e0d` em `guest_pc=0x7f0ce`; após o resumo, imprimiu `terminate called without an active exception`.
- A função recompilada contém decodificação `db` em `0x7f0c5` e `0x7f0cb`, seguida de instruções desalinhadas. O `--preflight` iniciado em `0x7f0c5` decodifica o trecho sem desconhecidas e mostra os bytes `4B BF 3C 1A 0F 83 FB 01`, indicando `MOV R15, imm64`; isso aponta para uma lacuna de descoberta/limite de função nesse caminho, que será validada com seed explícita.
- A seed `0x7f0c5` elevou as funções descobertas de 11.583 para 11.663. O runtime passou de `0x7f0ce`, e os 11 destinos únicos reduziram os alvos indiretos pendentes de 12 para 3.
- CTest passou 6/6, incluindo teste direcionado de `MOV R15, imm64` com prefixo REX.X.
- A nova falha é a leitura `0xffffcaff` em `guest_pc=0x17bf47`, registrada na Meta 292.

## Escopo
Confirmar instrução e registradores em `0x7f0ce`, registrar destinos indiretos observados, corrigir a causa da leitura inválida, adicionar teste direcionado, executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- A leitura inválida e as chamadas indiretas têm causa identificada e tratamento validado.
- CTest passa e a execução avança além de `0x7f0ce`.
- Meta e documentação consolidada estão atualizadas e publicadas.
