# Status — Meta 198

## Estado: Concluída

- [x] Corrigir MOV entre registradores e memória relativa a RIP.
- [x] Testar as larguras de 16, 32 e 64 bits.
- [x] Dividir a saída C++ extensa em unidades de compilação menores no mesmo build.
- [x] Validar ctest 5/5, coverage e builds PS4 e PS5.
- [x] Executar os dois binários e registrar os limites atuais.

## Resultados

- PS4: 35.228 de 37.033 instruções decodificadas (95,126%), 178/830 NIDs resolvidos. O executável encerra com código 1 após chamadas indiretas sem destino registrado.
- PS5: 5.537.891 de 5.818.967 instruções decodificadas (95,1697%), 185/664 NIDs resolvidos. O executável ainda lança out_of_range ao acessar um endereço fora da memória mapeada.
- A mudança na descoberta e decodificação alterou a população medida pelo coverage. As porcentagens não são diretamente comparáveis às da Meta 197.
- O compilador gerado foi dividido em arquivos de até aproximadamente 4 MiB, salvo funções individuais maiores, para reduzir o consumo de memória durante a compilação.
- Executáveis em `work/PS4/CUSA47783_Vampire_Survivors/build/cmake-mingw/VampireSurvivorsPS4.exe` e `work/PS5/PPSA21703_Vampire_Survivors/build/cmake-mingw/VampireSurvivorsPS5.exe`.
