# Meta 302 — Resolver o recurso `White.gnf` do pacote interno do Limbo

## Objetivo
Identificar e implementar a leitura correta de `/app0/Textures/White.gnf` a partir de `limbo_boot.pkgps4`, preservando os bytes reais do recurso.

## Evidência
- O `data.pak` montado contém 34 entradas, incluindo `limbo_boot.pkgps4` (19.953.303 bytes), mas não contém uma entrada direta `/app0/Textures/White.gnf`.
- O rastreamento do VFS mostra a sequência `/app0/Config.xml`, `/app0/limbo_boot.pkgps4`, `/app0/settings.txt` e `/app0/Textures/White.gnf`.
- A abertura de `White.gnf` retorna `-1`; em seguida, o runtime lê um endereço inválido em `guest_pc=0x1bb133`.
- `limbo_boot.pkgps4` usa cabeçalho de 16 bytes (`count`, magic `0xDE6E77CB`, reservado e offset da área de dados) e registros de 12 bytes na ordem `hash, offset, tamanho`. O hash do registro 1332 é `CRC32("textures/white.gnf") = 0xC59FEB6A`.
- Com a tabela alinhada no offset 16, o registro confirmado tem offset lógico `0x123C012` e tamanho `0x300`. O cabeçalho contém 1633 registros, então a base física da área de dados é `0x4C90`.
- O offset físico correto é `0x4C90 + 0x123C012 = 0x1240CA2`. Nesse ponto estão os bytes `47 4E 46 20 F8 00 00 00`, o cabeçalho GNF esperado. O EOF também confere com o maior offset lógico mais a base.
- O rastreamento de aberturas confirma que o bootstrap usa `Config.xml`, `limbo_boot.pkgps4`, `settings.txt` e `Textures/White.gnf`; não abre `image_key.bin` nem `limbo_runtime.pkgps4` antes da falha.
- O leitor guest em `sub_1ba500` solicita 8 bytes e exige o magic `GNF ` (`0x20464E47`). Somar a base de dados ao offset lógico entrega o magic correto e a execução passa de `0x1bb133`.
- `VfsDevice::open` só encontra arquivos com caminho exato no PAK ou no diretório local; não há resolução de caminhos de pacotes internos.

## Escopo
Decodificar a estrutura do pacote e entregar o conteúdo GNF no offset físico correto; manter limites seguros; adicionar testes direcionados; validar com CTest, build do Limbo e execução canônica.

## Critérios de conclusão
- `/app0/Textures/White.gnf` é lido a partir da entrada real do pacote interno e os bytes entregues começam com o magic GNF `47 4E 46 20`.
- O teste cobre entrada encontrada, entrada ausente e limites inválidos do pacote.
- CTest passa e a execução do Limbo avança além do erro atual.
- A documentação de progresso é atualizada e publicada.
