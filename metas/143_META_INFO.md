# Meta 143 — HLEs stdio `fgetc` / `fputc`

## Objetivo
Implementar e resolver `fgetc` (`AEuF3F2f8TA`) e `fputc` (`aZK8lNei-Qw`) com handles VFS.

## Escopo
1. Ler um byte ou escrever um byte por handle, usando EOF em falha/fim.
2. Mapear NIDs e testar leitura/escrita sequencial.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
