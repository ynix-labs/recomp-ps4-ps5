# Status — Meta 302

## Estado: Em andamento

## Checklist
- [x] Confirmar a ordem das aberturas de arquivo durante o bootstrap.
- [x] Confirmar que `White.gnf` não está entre as entradas diretas do `data.pak`.
- [x] Confirmar que o VFS retorna `-1` para `White.gnf` e que `limbo_boot.pkgps4` contém dados GNF.
- [x] Identificar registros de 12 bytes e confirmar CRC32 minúsculo do caminho de `White.gnf` contra o registro 1332.
- [x] Implementar a resolução do índice por CRC32 com validação de limites e testes de caminho ausente/entrada inválida.
- [x] Confirmar que a execução real abre o descritor da entrada 1332 e lê 8 bytes.
- [ ] Decodificar ou identificar a transformação do payload: os bytes brutos não começam pelo magic GNF.
- [ ] Fazer o Limbo avançar além de `guest_pc=0x1bb133`.
- [x] Executar CTest (6/6), build do Limbo e uma execução canônica; registrar o erro ainda presente.
- [ ] Atualizar a documentação consolidada e publicar no GitHub.

O índice e o hash do caminho estão confirmados. O conteúdo entregue ainda não foi validado como GNF e o runtime mantém a falha atual; esta meta permanece aberta.
