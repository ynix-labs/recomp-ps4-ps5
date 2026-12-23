# Meta 130 — HLEs stdio de leitura

## Objetivo
Resolver os imports libc ativos `fopen` (`xeYO4u7uyJ0`), `fread` (`lbB+UlZqVG0`), `fseek` (`rQFVBXp-Cxg`), `ftell` (`Qazy8LmXTvw`) e `fclose` (`uodLYyUip20`) sobre o VFS guest.

## Escopo
1. Implementar abertura em modo leitura, leitura por itens, seek, posição e fechamento usando handles do VFS.
2. Mapear NIDs e testar fluxo de arquivo em `/app0`.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
