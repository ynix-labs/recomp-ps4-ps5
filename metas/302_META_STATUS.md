# Status — Meta 302

## Estado: Concluída (100%)

## Checklist
- [x] Confirmar a ordem das aberturas de arquivo durante o bootstrap.
- [x] Confirmar que `White.gnf` não está entre as entradas diretas do `data.pak`.
- [x] Confirmar que o VFS retorna `-1` para `White.gnf` e que `limbo_boot.pkgps4` contém dados GNF.
- [x] Confirmar cabeçalho de 16 bytes e registros `hash/offset/tamanho`; confirmar CRC32 minúsculo contra o registro 1332.
- [x] Corrigir alinhamento e base: offset lógico `0x123C012`, base `0x4C90`, offset físico `0x1240CA2`, tamanho `0x300`.
- [x] Implementar a resolução do índice por CRC32 com validação de limites e testes de caminho ausente/entrada inválida.
- [x] Confirmar que a execução real abre o descritor da entrada 1332 e lê 8 bytes.
- [x] Rastrear as aberturas após o ajuste: `Config.xml`, `limbo_boot.pkgps4`, `settings.txt` e `Textures/White.gnf`; `image_key.bin` e `limbo_runtime.pkgps4` não são abertos antes da falha.
- [x] Confirmar no arquivo real que `0x1240CA2` contém `47 4E 46 20 F8 00 00 00`.
- [x] Fazer o Limbo avançar além de `guest_pc=0x1bb133`; a execução seguinte chegou a `0x7f0ce`.
- [x] Executar CTest (6/6), build do Limbo e uma execução canônica; registrar o erro ainda presente.
- [x] Atualizar a documentação consolidada e publicar no GitHub; a investigação do payload continua aberta.

O índice usa offsets relativos à base física `0x4C90`. O registro 1332 aponta ao GNF real em `0x1240CA2`; CTest passou 6/6, a build canônica terminou e a execução avançou além de `0x1bb133`. O bloqueio seguinte está registrado na Meta 303.
