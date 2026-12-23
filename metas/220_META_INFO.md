# Meta 220 — MOVSX de memória

## Objetivo
Traduzir MOVSX de byte ou word em memória para registradores de 32 e 64 bits.

## Evidência
O preflight PS4 para em 0x12415B6, MOVSX RCX, byte [RBP-0x278].

## Critérios
Testar extensão de sinal, endereços e emissão, repetir ctest e preflight.
