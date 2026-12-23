# Meta 194 — locale global PS4/PS5

## Objetivo
Implementar o getter e setter do ponteiro `std::locale` global nos runtimes PS4 e PS5.

## Evidência inicial
- PS4: 177/830 NIDs resolvidos; `hEQ2Yi4PJXA` (`_Getgloballocale`) está pendente.
- PS5: 184/664 NIDs resolvidos; o mesmo getter está pendente.
- O setter `1TaQLyPDJEY` é a operação correspondente no catálogo, embora não apareça nesses imports.
- `aerolib.csv` confirma os símbolos Microsoft STL e os jogos incluem imports em `libc`.
- Pastas ativas de projeto: `work/PS4/.../build` e `work/PS5/.../build`.

## Critérios
- Manter um ponteiro de locale global por `MemorySpace` com acesso sincronizado.
- Resolver e testar getter/setter nos dois perfis.
- Validar `ctest`, coverage e builds gerados de PS4 e PS5.

> Meta criada antes das alterações e do próximo push.

## Resultado
- Getter e setter mantêm o ponteiro global por `MemorySpace` sob mutex.
- PS4 atingiu 178/830 NIDs e PS5 185/664. Cobertura de instruções permaneceu em 97,9266% e 96,5671%, respectivamente.
- `ctest` 5/5 e builds gerados PS4/PS5 concluídos.
