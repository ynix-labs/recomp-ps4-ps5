# Meta 113 — HLE `_Locksyslock` / `_Unlocksyslock`

## Objetivo
Implementar os locks internos do runtime C importados pelo ELF PS5 (`kALvdgEv5ME` e `9nf8joUTSaQ`) para permitir sincronização de estado interno da biblioteca.

## Escopo
1. Implementar locks reentrantes indexados pelo identificador passado no ABI.
2. Registrar os NIDs do runtime C e testar acquire/release.
3. Rodar `ctest` e medir NIDs resolvidos no ELF PS5.
