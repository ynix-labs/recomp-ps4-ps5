# Meta 218 — VMOVDQU YMM no PS4

## Objetivo
Traduzir VMOVDQU/VMOVDQA de 256 bits para preservar as duas metades.

## Evidência
O preflight de sub_1240c20 no PS4 para em 0x1240C4B, VMOVDQU RIP relativo. A função gerada anteriormente terminava com a pilha desequilibrada.

## Critérios
Testar leitura, gravação e registradores YMM, executar ctest e repetir o preflight nos ELF.
