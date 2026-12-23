# Status — Meta 201

## Estado: Concluída (100%)

- [x] Decodificar VBROADCASTSS XMM relativo a RIP.
- [x] Emitir gravações VMOV relativas a RIP.
- [x] Testar decodificação, endereço e emissão.
- [x] Validar ctest 5/5 e builds PS4 e PS5.
- [x] Executar os binários reais.

## Resultados

- Coverage PS4 95,1378%, 178/830 NIDs. PS5 95,1979%, 185/664 NIDs.
- PS4 encerra com código 1 e chamadas indiretas não registradas.
- PS5 avança até outra falha de endereço em sub_4893d0. A próxima instrução não suportada é MOVZX relativo a RIP em 0x489650.
