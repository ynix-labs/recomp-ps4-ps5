# Meta 164 — Tabela guest `_Getpctype`

## Objetivo
Resolver `_Getpctype` (NID `sUP1hBaouOw`) retornando tabela guest estável de classificação ASCII compatível com os bits CRT usados por `isalpha`, `isdigit`, `isspace` etc.

## Escopo
1. Materializar tabela de 257 entradas `uint16_t` com slot anterior para EOF e valores 0–255.
2. Testar flags para letra maiúscula, dígito, whitespace e EOF.
3. Build, `ctest` e medição dos NIDs PS5.
