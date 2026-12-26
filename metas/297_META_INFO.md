# Meta 297 — Leitura inválida em `0x1a968c` no bootstrap do Limbo

## Objetivo
Investigar a leitura inválida registrada em `guest_pc=0x1a968c` após o import `sceKernelSetEventFlag` ser resolvido e remover os dois destinos indiretos pendentes observados no runtime.

## Evidência
- Meta 296 passou CTest 6/6 e o import `IOnSvHzqu6A#n#l` em `0x511158` foi mapeado para `sceKernelSetEventFlag`.
- A execução avançou até `guest_pc=0x1a968c` e falhou ao ler um endereço inválido `0x1863894c20438b68`.
- A função recompilada em `0x1a9670` carrega `RAX` de `[R15]` em `0x1a9680` e lê `[RAX+0x20]` durante a chamada indireta em `0x1a968c`.
- Também foram observados destinos indiretos sem registro `0x1ba500` (origem `0x3623fc`) e `0x1b7a80` (origem `0x1a6684`).

## Escopo
Validar os registradores e a estrutura acessada na função `0x1a9670`, corrigir a causa da leitura inválida, registrar os destinos indiretos corretos, adicionar testes direcionados, executar CTest e uma geração/execução canônica do Limbo e atualizar os documentos antes de publicar.

## Critérios de conclusão
- Não ocorre leitura inválida em `guest_pc=0x1a968c`.
- Os alvos indiretos observados são resolvidos ou explicados com evidência.
- CTest passa e o Limbo avança até um novo estado runtime documentado.
- Meta e documentação consolidada são atualizadas e publicadas.
