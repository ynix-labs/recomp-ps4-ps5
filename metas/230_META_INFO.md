# Meta 230 — Atributos de mutex e VMOVLHPS

## Objetivo
Atender a inicialização de atributos de mutex no PS4 e traduzir VMOVLHPS no PS5.

## Evidência
O PS4 chega a scePthreadMutexattrInit. O PS5 para em 0x13A911C.

## Critérios
Testar ciclo de vida dos atributos e seleção das metades de VMOVLHPS.
