# Status — Meta 394

## Estado: Concluída (100%)

- [x] Confirmar magic `0x171C28EA` no `limbo_runtime.pkgps4` real.
- [x] Confirmar que o slot final contado cruza para conteúdo de asset (`chapter1 = ...`) em vez de um registro sentinela.
- [x] Implementar o magic runtime conhecido e ignorar o slot final que já pertence à área de dados.
- [x] Cobrir parsing e busca de asset runtime pelo `VfsDevice`.
- [x] Passar CTest 6/6 e build canônica do Limbo (código 0).
- [x] Executar o Limbo por 30 segundos: o parser ainda reporta 624 vs. 8.720; zero submits GNM e flips.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- A fixture de runtime com magic `0x171C28EA` foi aberta pelo VFS, e o asset interno foi lido byte a byte.
- A leitura do runtime pkg está corrigida, mas não alterou o shader carregado do pacote boot. Primeiro frame ainda não confirmado; a Meta 393 segue aberta.
