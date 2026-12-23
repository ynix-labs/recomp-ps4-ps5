# Status — Meta 204

## Estado: Concluída (100%)

- [x] Implementar VMOVDDUP e VUNPCKLPD relativos a RIP.
- [x] Implementar MOV de byte para RIP, incluindo registradores de byte alto.
- [x] Testar decodificação e emissão.
- [x] Validar ctest 5/5 e builds PS4 e PS5.
- [x] Executar os dois binários.

## Resultados

- Coverage PS4 95,1237%, 178/830 NIDs. PS5 95,2903%, 185/664 NIDs.
- A comparação com objdump não encontra diferenças de comprimento em sub_4893d0.
- PS4 ainda encerra com código 1. PS5 ainda falha ao formatar argv.
- A instrumentação localizou outro callback desequilibrado, sub_846aa0, que usa VMOVLPS relativo a RIP.
