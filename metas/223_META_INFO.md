# Meta 223 — VMOVD e VMOVQ entre registradores

## Objetivo
Traduzir transferências VEX entre registradores gerais e XMM, zerando a parte superior de YMM quando o destino é vetorial.

## Evidência
O preflight PS4 encontra VMOVD XMM0, ESI em 0x124184B.

## Critérios
Testar sentidos, larguras e registradores estendidos.
