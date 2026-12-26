# Meta 297 — Leitura inválida em `0x1a968c` no bootstrap do Limbo

## Objetivo
Investigar a leitura inválida registrada em `guest_pc=0x1a968c` após o import `sceKernelSetEventFlag` ser resolvido e avançar o bootstrap do Limbo.

## Evidência
- Meta 296 passou CTest 6/6 e o import `IOnSvHzqu6A#n#l` em `0x511158` foi mapeado para `sceKernelSetEventFlag`.
- A execução avançou até `guest_pc=0x1a968c` e falhou ao ler um endereço inválido `0x1863894c20438b68`.
- A função recompilada em `0x1a9670` carrega `RAX` de `[R15]` em `0x1a9680` e lê `[RAX+0x20]` durante a chamada indireta em `0x1a968c`.
- Também foram observados destinos indiretos sem registro `0x1ba500` (origem `0x3623fc`) e `0x1b7a80` (origem `0x1a6684`).
- Com seeds adicionais em `0x1ba500` e `0x1b7a80`, a leitura inválida desapareceu e a execução avançou para o import `gfP0im5Z3g0#o#n` em `0x510dc8`, identificado como `ldiv`.
- A geração descobriu 11.886 funções. O runtime ainda registrou novos alvos virtuais sem resolução; eles não causaram falha de memória nessa execução.

## Escopo
Validar a função `0x1a9670`, adicionar os seeds que removem a leitura inválida, executar o Limbo e registrar o próximo bloqueio; manter os novos alvos virtuais sem resolução como evidência para investigação posterior.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x1a968c`.
- Os dois alvos que antecederam a falha são incluídos nos seeds e a leitura inválida desaparece.
- O Limbo avança até um novo estado runtime documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
