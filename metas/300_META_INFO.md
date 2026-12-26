# Meta 300 — Leitura inválida em `0x1a62fd` no bootstrap do Limbo

## Objetivo
Investigar o ponteiro inválido carregado durante a função `0x1a62f0` e avançar o Limbo após a Meta 299 remover a falha em `0x3bfc0`.

## Evidência
- A Meta 299 adicionou seeds decodificáveis e reduziu destinos indiretos sem registro de 48 para 34.
- O runtime agora falha ao ler `0x0400000100000027` em `guest_pc=0x1a62fd`.
- Em `0x1a62fa`, a função `0x1a62f0` carrega `RDI` de `[RCX]`; em `0x1a62fd`, tenta ler `[RDI+0x28]`.
- `0x1a62f0` foi alcançada como alvo indireto da chamada em `0x3bf39`.
- Permanecem destinos virtuais sem registro, incluindo `0x1baf20`, que não passou no preflight a partir desse endereço.
- O preflight em `0x1baf20` decodifica 94 instruções antes de parar em `0x1bb19c`; esse alvo e os destinos decodificáveis do resumo foram semeados na geração seguinte.
- Depois desses seeds, o resumo passou a indicar zero destinos indiretos sem registro. A falha avançou para `guest_pc=0x1bb133` dentro de `sub_1baf20`.

## Escopo
Identificar a origem dos argumentos da chamada em `0x3bf39`, validar o ponteiro passado a `0x1a62f0`, semear destinos indiretos decodificáveis e avançar até um novo estado runtime documentado.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x1a62fd`.
- Destinos sem registro caem a zero e o Limbo avança até um novo estado documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
