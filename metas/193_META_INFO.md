# Meta 193 — HLE `std::locale::facet::_Register` PS4/PS5

## Objetivo
Resolver o NID pendente `QW2jL1J5rwY` (`std::locale::facet::_Register`) nos imports de Vampire Survivors PS4 e PS5.

## Evidência inicial
- PS4: 176/830 NIDs resolvidos; `QW2jL1J5rwY#q#o` está pendente.
- PS5: 183/664 NIDs resolvidos; `QW2jL1J5rwY#j#j` está pendente.
- `aerolib.csv` identifica o símbolo como `_ZNSt6locale5facet9_RegisterEv`.
- A implementação do Microsoft STL registra a facet para destruição estática no encerramento do processo; os perfis PS4 e PS5 compartilham o mesmo NID.
- Reutilizar as pastas existentes `work/PS4/.../build` e `work/PS5/.../build`.

## Critérios
- Registrar a chamada HLE e manter a facet guest referenciada durante a vida do processo.
- Resolver o NID nos perfis PS4 e PS5 e cobrir o comportamento com teste.
- Validar `ctest`, coverage e builds gerados PS4/PS5.

> Meta criada antes das alterações e do próximo push.

## Resultado
- HLE registra o endereço guest da facet por `MemorySpace` para a vida do processo e contabiliza a chamada.
- NID `QW2jL1J5rwY` resolvido nos dois perfis: PS4 177/830 NIDs; PS5 184/664 NIDs.
- Coverage de instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- `ctest` 5/5 passou; builds gerados PS4 e PS5 concluídos na pasta ativa `build`, um executável por jogo.
