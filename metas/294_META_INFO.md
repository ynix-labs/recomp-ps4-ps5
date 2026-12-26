# Meta 294 — Destinos indiretos e leitura inválida em `0x1a8f00` no Limbo

## Objetivo
Investigar e corrigir a leitura inválida em `guest_pc=0x1a8f00` após a Meta 293 adicionar `vsprintf`, e tratar os seis destinos indiretos não registrados.

## Evidência
- A Meta 293 resolveu `jbz9I9vkqkk` como `vsprintf`; CTest passou 6/6 e a execução não parou mais no import `0x510DF0`.
- O novo erro é leitura inválida de `0x7265646e6d` (491327352429) em `guest_pc=0x1a8f00`, tamanho 4.
- Foram registrados seis alvos indiretos: `0x30210`, `0x2FAB0`, `0x192D50`, `0x1B7A20` e `0x1A6540` (este repetido).
- `--preflight` iniciado em `0x1a8f00` decodifica duas instruções; verificar estado guest e influência dos alvos antes de alterar semântica.
- A geração com os cinco destinos reduziu pendências de seis para uma e removeu a leitura inválida. O novo estado é o import `sceKernelCreateEventFlag` em `0x511148`, tratado pela Meta 295.

## Escopo
Adicionar os destinos observados como seeds, investigar o valor inválido e a instrução em `0x1a8f00`, corrigir a causa com teste, executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- A leitura inválida e os destinos indiretos têm causa identificada e tratamento validado.
- CTest passa e Limbo avança além de `0x1a8f00`.
- Meta e documentação consolidada são atualizadas e publicadas.
