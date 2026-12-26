# Meta 307 — Argumentos de texto no despacho de `0x1bb133` no Limbo

## Objetivo
Determinar por que o método virtual `sub_1baf20`, chamado durante o bootstrap, recebe fragmentos de `textures.gnf` e usa `0x73657275` (`"ures"`) como índice de uma tabela, causando a leitura inválida em `0x1bb133`.

## Evidência atual
- A build canônica usa `data.pak` de 159.093.770 bytes, gerado a partir da raiz extraída do jogo, e recompila 12.302 funções.
- O runtime chega a `sub_1baf20` por `sub_1a9650`. O objeto em `RDI=0x1616850` tem vptr `0x502ef0`; a entrada `vptr+0x20` contém `0x1baf20`.
- Um watchpoint desde `ps4_entry` observou as escritas do vptr em `0x1616850`: `0x501cd0` por `sub_1a7870`, `0x501eb0` por `sub_1a8f40` e o valor final `0x502ef0` por `sub_1baec0`. A chamada falha depois da terceira escrita; ainda falta provar se a sequência é válida para esse objeto.
- Na entrada de `sub_1baf20`, os argumentos observados são `RDI=0x1616850`, `RSI=0x73657275` (`"ures"`), `RDX=0x74786574` (`"text"`), `RCX=0x6968772f` (`"/whi"`), `R8=0x672e6574` (`"te.g"`) e `R9=0x666e` (`"nf"`). `RDX`, `RSI`, `R8` e `R9` formam os bytes de `textures.gnf`.
- A reprodução atual no GDB, executada com o diretório de trabalho correto para montar `data.pak`, confirmou a cadeia `sub_1a6540 -> sub_1a6630 -> sub_1a9650 -> sub_1baf20`. O `CpuContext` na entrada mantém os mesmos cinco fragmentos textuais; não houve perda deles entre a geração do executável e a chamada virtual.
- Em uma execução completa sob GDB, `sub_1a9650` foi chamado uma única vez antes da falha, com `RSI=1` (um registro), `RDX=0x256df70` (base do registro) e `RDI=0x1616850` (objeto). O erro ocorre no primeiro e único item, sem despacho anterior que pudesse alterar o estado.
- O dump da memória guest em `0x256df70` mostrou os dwords do registro como `text`, zero, `ures`, `/whi`, zero, `te.g`, zero, `0xffffffff`, zero, `nf`. `sub_1a9650` lê esses campos e os encaminha nos registradores usados na chamada virtual; portanto, os fragmentos já estão no registro antes do despacho.
- O mesmo rastreamento capturou `sub_1baec0` sendo chamado por `sub_1b7a80`, que aloca 736 bytes e grava o objeto retornado. O construtor escreve `0x502ef0` no início do objeto. Isso explica a vtable final como parte da construção do objeto e enfraquece a hipótese de corrupção aleatória do vptr.
- Em `0x1bb104`, o código recompilado carrega `ECX` do local que guardou o `ESI` de entrada. Em `0x1bb133`, usa `RBX + RCX*4 + 664`; com `RBX=0x1616850` e `RCX=0x73657275`, a leitura de 4 bytes tentaria `0x1cef734bc`, fora da memória mapeada.
- O código gerado de `sub_1baf20` chega a essa leitura por fluxo sequencial dentro da função; a instrução está decodificada. O próximo passo é demonstrar por que o dispatcher entrega o registro textual a essa entrada virtual ou corrigir a assinatura/layout antes da chamada.
- O vptr e o alvo da chamada estão registrados; o resumo do runtime mostra zero destinos indiretos sem registro. A falha atual não é um alvo virtual ausente.
- `ctest --test-dir build --output-on-failure` passou 6/6 na medição atual; `e2e_pipeline_tests` passou em 44,17 s. A cobertura foi medida novamente na mesma rodada.
- Cobertura atual do SELF: 10.662 funções, 611.745 instruções, 609.291 decodificadas (99,5989%), 2.454 desconhecidas e 145/547 NIDs resolvidos. A inspeção de `0x1bb133` confirma uma leitura indexada decodificada.
- `python tools/ynix_query.py run limbo --seconds 15` reproduziu a falha com `data.pak` montado: leitura inválida em `0x1bb133` após cerca de 2,5 s; 509 chamadas HLE, zero syscalls desconhecidas e zero destinos indiretos sem registro. O processo encerrou com `terminate called without an active exception`; ainda não há primeiro frame.
- Captura GDB adicional (26/12/2026): em `sub_1a6540`, `RCX=0x160bc00` aponta para os bytes literais `textures/white.gnf`. A função copia os cinco dwords dessa entrada para o registro e chama `sub_1a6630`; o callback de entrada está no slot `+0x98` da vtable pai `0x502980`. O registro de 40 bytes em `0x256df68` contém hash `0x768d5fc6`, contagem 1 e os cinco dwords textuais. O callback final `sub_1baf20` interpreta um dword textual (`"ures"`) como índice. Isso confirma incompatibilidade entre a representação da chave e o contrato consumido pelo callback; a seleção/representação responsável ainda precisa ser localizada.
- A origem da chamada foi rastreada um nível acima: `sub_1af0d0` chama `sub_1a9870` em `0x1af165`; `sub_1a9870` recebe um contêiner guest em `0x256e2a0` que aponta para `0x160bc00`, com contagem 1, e despacha para `sub_1a6540`. `sub_1af0d0` também referencia o literal `Textures/White.dds` em `0x3d2dd0`. Assim, a chave GNF entra pelo caminho de inicialização do recurso branco, antes da criação do objeto de atributos.
- A execução GDB mais recente encontrou `sub_1ba500` antes de `sub_1baf20`. O objeto que contém a chave começa em `0x160bbd0`, tem vptr `0x501250`, o campo em `+0x18` contém `0x300`, e o texto `textures/white.gnf` começa em `+0x30`. Portanto, os 20 bytes interpretados como argumentos vêm do campo de nome do objeto de recurso; eles não são o payload GNF (o payload real tem 0x300 bytes).
- O objeto destino em `0x1616850` tem a tabela iniciada em `+0x280` preenchida com zeros e sentinelas `0xffffffff` antes da chamada. A execução ainda falha ao usar o segundo dword da chave como índice; não foi identificado um índice numérico correspondente no registro nem no objeto destino.
- Medição repetida em 26/12/2026: CTest passou 6/6 (45,61 s); cobertura 10.662 funções, 611.745 instruções, 609.291 decodificadas (99,5989%), 2.454 desconhecidas e 145/547 NIDs resolvidos. O comando de cobertura saiu com código 0. A execução GDB voltou a reproduzir a leitura inválida em `0x1bb133`, sem primeiro frame.

## Escopo
Rastrear a origem e o layout do registro de 40 bytes que chega ao despacho de `sub_1a9650`, confirmar a semântica da vtable `0x502ef0` e corrigir a chamada/assinatura que combina esse objeto com os argumentos textuais. Preservar os limites de memória; não mascarar a leitura inválida.

## Critérios de conclusão
- A origem dos argumentos `textures.gnf` e a função dos campos do registro estão demonstradas.
- A chamada não tenta usar um fragmento textual como índice e o runtime avança além de `0x1bb133` sem erro de memória.
- CTest, build canônica, cobertura e execução do Limbo foram medidos novamente.
- O próximo gargalo e a ausência/presença de primeiro frame ficam documentados antes do push.
