# Meta 224 — VPSHUFD entre registradores

## Objetivo
Traduzir VPSHUFD VEX com seleção de quatro palavras por faixa de 128 bits.

## Evidência
O preflight PS4 encontra VPSHUFD em 0x124184F.

## Critérios
Testar máscaras, sobreposição de registradores e limpeza de YMM no modo de 128 bits.
