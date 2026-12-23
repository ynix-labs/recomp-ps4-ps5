# Meta 155 — Conversão C++ unsigned `_Stoul`

## Objetivo
Resolver `_Stoul` (NID `zlfEH8FmyUA`) como conversão guest de string para inteiro unsigned com base e end pointer.

## Escopo
1. Ler texto guest, converter base 0/2–36 e gravar `endptr` guest opcional.
2. Testar decimal, hexadecimal e ponteiro final.
3. Build, `ctest` e medição de NIDs PS5.
