# Status — Meta 214

## Estado: Concluída (100%)

- [x] Preservar 32 bytes em movimentos YMM entre registradores e memória.
- [x] Testar endereços de pilha e RIP.
- [x] Compilar a ferramenta e executar ctest, 5/5 suítes.
- [x] Repetir preflight e cobertura dos ELF reais.

## Resultados
O preflight PS5 alcança VEXTRACTPS em 0x13A924D. Cobertura PS4 95,1237%, PS5 95,3069%. Os jogos ainda não foram recompilados com estas mudanças.
