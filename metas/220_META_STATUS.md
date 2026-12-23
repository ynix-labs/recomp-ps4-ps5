# Status — Meta 220

## Estado: Concluída (100%)

- [x] Traduzir MOVSX de byte e word em memória.
- [x] Testar endereços e extensão de sinal, executar ctest, 6/6 suítes.
- [x] Validar preflight e gatekeeper.

## Resultados
O preflight PS4 avançou para CMP R8B, R9B em 0x12415E8.
O gate mediu 96,1077% no PS4 e 95,6343% no PS5. Os jogos não foram recompilados.
MOVSX com destino de 16 bits permanece sem suporte explícito.
