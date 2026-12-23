# Status — Meta 203

## Estado: Concluída (100%)

- [x] Identificar chamadas PLT omitidas.
- [x] Resolver thunks FF 25 para slots HLE conhecidos.
- [x] Testar emissão com um PLT sintético.
- [x] Validar ctest 5/5 e builds PS4 e PS5.
- [x] Executar ambos os jogos.

## Resultados

- Coverage PS4 95,1237%, 178/830 NIDs. PS5 95,2892%, 185/664 NIDs.
- PS4 encerra com código 1 após chamadas indiretas não registradas.
- PS5 deixa o laço anterior e volta a falhar ao formatar argv. A função sub_4893d0 ainda é truncada por outras instruções não suportadas.
- Arquivos C++ gerados sem alterações preservam sua data para permitir recompilação incremental.
