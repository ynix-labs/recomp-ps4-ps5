# Meta 302 — Resolver o recurso `White.gnf` do pacote interno do Limbo

## Objetivo
Identificar e implementar a leitura correta de `/app0/Textures/White.gnf` a partir de `limbo_boot.pkgps4`, incluindo qualquer transformação exigida pelos dados do pacote, sem inventar ou substituir o conteúdo do recurso.

## Evidência
- O `data.pak` montado contém 34 entradas, incluindo `limbo_boot.pkgps4` (19.953.303 bytes), mas não contém uma entrada direta `/app0/Textures/White.gnf`.
- O rastreamento do VFS mostra a sequência `/app0/Config.xml`, `/app0/limbo_boot.pkgps4`, `/app0/settings.txt` e `/app0/Textures/White.gnf`.
- A abertura de `White.gnf` retorna `-1`; em seguida, o runtime lê um endereço inválido em `guest_pc=0x1bb133`.
- `limbo_boot.pkgps4` começa com magic `0xDE6E77CB` e registros de 12 bytes com deslocamento, tamanho e hash. O hash do registro 1332 é `CRC32("textures/white.gnf") = 0xC59FEB6A`, e o registro fica dentro dos limites do arquivo.
- O registro confirmado tem offset `0x123BE62` e tamanho `0x1B0`. A associação por hash identifica o registro e o VFS agora retorna um descritor para o caminho.
- A execução lê 8 bytes desse descritor; os bytes armazenados começam por `80 71 7F 8B 79 87 83 75`, não pelo cabeçalho GNF observado `47 4E 46 20`. O runtime permanece em `guest_pc=0x1bb133`, portanto a leitura bruta ainda não comprova um recurso válido.
- `VfsDevice::open` só encontra arquivos com caminho exato no PAK ou no diretório local; não há resolução de caminhos de pacotes internos.

## Escopo
Decodificar a estrutura e a transformação necessária para obter o conteúdo GNF válido; manter limites seguros; adicionar testes direcionados; validar com CTest, build do Limbo e execução canônica.

## Critérios de conclusão
- `/app0/Textures/White.gnf` é lido a partir da entrada real do pacote interno e os bytes entregues correspondem a um recurso GNF válido.
- O teste cobre entrada encontrada, entrada ausente e limites inválidos do pacote.
- CTest passa e a execução do Limbo avança além do erro atual.
- A documentação de progresso é atualizada e publicada.
