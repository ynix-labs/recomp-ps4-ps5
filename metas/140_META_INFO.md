# Meta 140 — HLE stdio `fwrite`

## Objetivo
Implementar `fwrite` (`MpxhMh8QFro`) e suporte a abertura VFS para escrita para completar fluxos stdio guest.

## Escopo
1. Abrir arquivo em modo `w`/`a`, gravar itens e persistir bytes por VFS.
2. Mapear `fwrite`, testar criação, append, tamanho e leitura de retorno.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
