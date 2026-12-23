# Meta 225 — VMOVDQU de 128 bits em memória

## Objetivo
Traduzir cargas e escritas VEX de 128 bits com endereçamento base, índice e RIP.

## Evidência
O preflight PS4 encontra VMOVDQU [RAX], XMM0 em 0x124106A.

## Critérios
Testar endereços e limpeza da metade superior na carga.
