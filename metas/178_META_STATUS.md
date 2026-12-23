# Status — Meta 178

## Estado: Concluída (100%)

- [x] Inspecionado o `libc.prx` real do pacote PPSA21703 e confirmado que D1/D2 encaminham para a mesma cadeia de destruição.
- [x] Implementada HLE para limpar o `std::string` guest no layout observado e libertar armazenamento reconhecido pelo HeapAllocator. Buffers externos geram diagnóstico explícito.
- [x] D1 e D2 registrados para a mesma rotina.
- [x] Testes cobrem string inline, string heap e string grande com cabeçalho de alocação.
- [x] `ctest`: 5/5.
- [x] PPSA21703: 132/664 NIDs resolvidos (antes: 131/664).
- [x] Projeto C++ gerado compilado como `VampireSurvivors.exe`.

## Limitação conhecida
O módulo usa `operator delete` interno; esta HLE libera buffers apenas quando pertencem ao HeapAllocator do runtime. Buffers de um alocador guest externo são reportados, não liberados.
