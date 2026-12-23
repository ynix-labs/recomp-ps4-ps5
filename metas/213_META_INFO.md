# Meta 213 — VSHUFPD de 256 bits

## Objetivo
Traduzir VSHUFPD entre registradores YMM com seleção independente em cada metade.

## Evidência
O preflight PS5 encontra VSHUFPD em 0x13A9243 após VINSERTF128.

## Critérios
Testar a máscara e os operandos, compilar a ferramenta, executar ctest e repetir o preflight.
