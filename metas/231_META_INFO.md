# Meta 231 — Protocolo de mutex e VSQRTPS

## Objetivo
Armazenar o protocolo dos atributos de mutex no PS4 e traduzir VSQRTPS no PS5.

## Evidência
PS4 para em scePthreadMutexattrSetprotocol. PS5 para em 0x13A9120.

## Critérios
Testar preservação dos atributos e raiz quadrada vetorial.
