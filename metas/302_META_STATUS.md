# Status — Meta 302

## Estado: Em andamento

## Checklist
- [x] Confirmar a ordem das aberturas de arquivo durante o bootstrap.
- [x] Confirmar que `White.gnf` não está entre as entradas diretas do `data.pak`.
- [x] Confirmar que o VFS retorna `-1` para `White.gnf` e que `limbo_boot.pkgps4` contém dados GNF.
- [x] Confirmar cabeçalho de 16 bytes e registros `hash/offset/tamanho`; confirmar CRC32 minúsculo contra o registro 1332.
- [x] Corrigir o alinhamento da tabela: offset `0x123C012`, tamanho `0x300`.
- [x] Implementar a resolução do índice por CRC32 com validação de limites e testes de caminho ausente/entrada inválida.
- [x] Confirmar que a execução real abre o descritor da entrada 1332 e lê 8 bytes.
- [x] Rastrear as aberturas após o ajuste: `Config.xml`, `limbo_boot.pkgps4`, `settings.txt` e `Textures/White.gnf`; `image_key.bin` e `limbo_runtime.pkgps4` não são abertos antes da falha.
- [x] Confirmar no loader guest a verificação de `GNF ` e o ramo de rejeição dos bytes reais de `White.gnf`.
- [ ] Decodificar ou identificar a transformação do payload: os bytes brutos `66 6E 80 72 72 6B 63 63` não começam pelo magic GNF.
- [ ] Fazer o Limbo avançar além de `guest_pc=0x1bb133`.
- [x] Executar CTest (6/6), build do Limbo e uma execução canônica; registrar o erro ainda presente.
- [x] Atualizar a documentação consolidada e publicar no GitHub; a investigação do payload continua aberta.

O índice, o hash e o layout do registro estão confirmados. O loader rejeita o payload por magic incompatível; codecs padrão testados não o decodificam. CTest passou 6/6, o build canônico terminou e a execução real ainda falha em `0x1bb133`. Esta meta permanece aberta até identificar a transformação correta e avançar o jogo.
