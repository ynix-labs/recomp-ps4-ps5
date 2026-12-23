# Meta 192 — HLE `strtoull` PS4/PS5

## Objetivo
Resolver o NID `5OqszGpy7Mg` (`strtoull`) pendente nos imports de Vampire Survivors PS4 e PS5.

## Evidência inicial
- PS4: 175/830 NIDs resolvidos; `5OqszGpy7Mg#q#o` está pendente.
- PS5: 182/664 NIDs resolvidos; `5OqszGpy7Mg#j#j` está pendente.
- `aerolib.csv` identifica o NID como `strtoull`; o runtime já contém conversão compatível em `_Stoul`.
- Reutilizar as pastas de projeto `work/PS4/.../build` e `work/PS5/.../build`.

## Critérios
- Implementar conversão guest `strtoull` com base e `endptr` conforme ABI System V.
- Testar conversão decimal/hexadecimal, ponteiro final e resolução nos perfis PS4/PS5.
- Validar `ctest`, coverage e builds gerados dos dois jogos.

> Meta criada antes das alterações e do próximo push.

## Resultado
- Implementada HLE `strtoull` com leitura guest, base numérica e atualização opcional de `endptr`.
- NID `5OqszGpy7Mg` resolvido nos dois perfis: PS4 176/830 NIDs; PS5 183/664 NIDs.
- Coverage de instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- `ctest` 5/5 passou; builds gerados PS4 e PS5 passaram na pasta ativa `build`, com um executável por jogo.
