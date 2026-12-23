# Status — Meta 199

## Estado: Concluída

- [x] Identificar a ausência do endereço de retorno na pilha convidada.
- [x] Implementar chamadas diretas e indiretas com endereço de retorno.
- [x] Preservar saltos de cauda sem inserir endereço de retorno.
- [x] Testar a emissão, executar ctest e compilar PS4 e PS5.
- [x] Executar os dois jogos e registrar os resultados.

## Resultados

- ctest 5/5. Builds PS4 e PS5 concluídos no diretório build de cada jogo.
- Coverage PS4 95,126%, 178/830 NIDs. O executável encerra com código 1 após chamadas indiretas não registradas.
- Coverage PS5 95,1697%, 185/664 NIDs. O executável ainda lança out_of_range ao formatar um argumento de printf.
- Os executáveis estão em build/cmake-mingw/VampireSurvivorsPS4.exe e build/cmake-mingw/VampireSurvivorsPS5.exe nas respectivas pastas dos jogos.
