# Meta 313 — Persistir seeds validadas do Limbo

## Objetivo
Manter as seeds dinâmicas já validadas pelo bootstrap do Limbo em um manifesto versionado e aplicá-las automaticamente em toda geração feita por `tools/ynix_query.py`.

## Evidência inicial
- A Meta 311 adicionou suporte a seeds repetidas na ferramenta; a Meta 312 gerou com `0x192d00` e `0x1936d0`.
- Essa geração avançou além da vtable, mas depois falhou em `0x2486c1` com 12 alvos indiretos sem registro. O log mostrou seeds históricas ausentes, incluindo `0x18ba50`, `0x18c3b0`, `0x18c220`, `0x18aee0`, `0x1b7ca0` e `0x2e7b20`.
- As Metas 278–305 documentam outras entradas dinâmicas necessárias (incluindo as quatro seeds de vtable da Meta 304 e métodos de `0x7f0c5`, `0x17bf43`, `0x1936e0` e `0x1ba500`). O helper de build ainda exige que todas sejam informadas manualmente a cada geração.
- A primeira execução com o manifesto restaurou o avanço para `0x1a62fd`, mas revelou alvos decodificáveis ainda ausentes (`0x197b30`, `0x197c00`, `0x1b78c0`, `0x3a1e0`, `0x1936f0`, `0x307680`, `0x70080`) e a função parcial `0x1baf20` com continuação em `0x1bb19c`. O preflight confirmou os alvos adicionados; `0x2fb60` continua incompleto e fica fora do manifesto por enquanto.
- A geração com o manifesto ampliado descobriu 11.882 funções e avançou além de `0x1a62fd` até `0x2df2ff`. O runtime reportou 7 chamadas pendentes, com quatro destinos decodificáveis únicos: `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940`; preflight confirmou 2/343/2/2 instruções, respectivamente.

## Escopo
Criar `tools/seeds/limbo.txt` com as entradas validadas nas metas anteriores, carregar o manifesto automaticamente no build Limbo e combinar com seeds extras de `--seed`. Adicionar teste para as duas fontes e regenerar/compilar/executar o Limbo com a lista completa.

## Critérios de conclusão
- Uma geração Limbo sem `--seed` aplica todas as entradas do manifesto.
- Seeds explícitas repetidas continuam sendo adicionadas sem duplicar valores do manifesto.
- O teste confirma a lista final passada ao `ps4recomp`; execução e CTest medidos, e o Limbo não regride para os crashes anteriores.
- Cobertura, próximo gargalo e primeiro frame documentados; commit publicado no GitHub.
