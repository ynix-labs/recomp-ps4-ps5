# Meta 211 — Inserção de pista VEX

## Objetivo
Traduzir VINSERTPS de 128 bits entre registradores.

## Evidência
O preflight do callback PS5 em 0x13A8C10 encontra VINSERTPS em 0x13A9224.

## Critérios
Testar a seleção de pistas e máscara de zero, compilar a ferramenta, executar ctest e repetir o preflight no ELF real.
