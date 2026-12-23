# Meta 212 — VINSERTF128

## Objetivo
Traduzir VINSERTF128 entre registradores com armazenamento da metade superior de YMM.

## Evidência
O preflight identificou VINSERTF128 em 0x13A9237 no callback PS5.

## Critérios
Testar seleção da metade, sobreposição de registradores e repetir o preflight no ELF.
