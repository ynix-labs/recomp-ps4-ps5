# Meta 226 — VEXTRACTPS e UD2

## Objetivo
Traduzir VEXTRACTPS no PS5 e representar a instrução de exceção UD2 no PS4.

## Evidência
PS5 para em 0x13A924D (VEXTRACTPS). PS4 encontra UD2 em 0x1241D11.

## Critérios
Testar seleção de palavra e endereçamento. UD2 encerra o caminho de controle com diagnóstico explícito em execução.
