# Meta 219 — CMP AL imediato

## Objetivo
Traduzir CMP AL, imm8 e corrigir as flags de comparação de 8 bits.

## Evidência
O preflight PS4 de sub_1240c20 chega a 0x12415A6, CMP AL, 1.

## Critérios
Testar a decodificação e as flags, compilar a ferramenta, executar ctest e repetir o preflight.
