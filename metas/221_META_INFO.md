# Meta 221 — CMP de registradores de 8 bits

## Objetivo
Traduzir CMP r/m8, r8 e CMP r8, r/m8 para operandos em registradores.

## Evidência
O preflight PS4 encontra CMP R8B, R9B em 0x12415E8 após MOVSX.

## Critérios
Preservar a seleção de registradores e calcular flags de subtração de 8 bits.
Testar formas com e sem REX e repetir o preflight.
