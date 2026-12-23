# Status — Meta 200

## Estado: Concluída (100%)

- [x] Identificar o bloco de argumentos ausente.
- [x] Inicializar argc, argv e terminadores na memória convidada.
- [x] Testar a emissão e executar ctest 5/5.
- [x] Compilar e executar os dois jogos.

## Resultados

- PS4 e PS5 compilaram. O PS4 ainda encerra com código 1 e chamadas indiretas não registradas.
- No PS5, o erro mudou para acesso fora da memória em 1701667175 (0x656D6167). A inicialização ainda falha.
- Coverage PS4 95,126%, 178/830 NIDs. PS5 95,1697%, 185/664 NIDs.
