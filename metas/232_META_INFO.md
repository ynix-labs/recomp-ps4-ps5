# Meta 232 — Semáforos pthread e VANDPS

## Objetivo
Atender o ciclo básico de semáforos pthread no PS4 e VANDPS com operando de memória no PS5.

## Evidência
PS4 para em scePthreadSemInit. PS5 para em 0x13A9170, VANDPS [RBP-0xA0].

## Critérios
Testar contagem e espera não bloqueante, endereçamento e operação vetorial.
