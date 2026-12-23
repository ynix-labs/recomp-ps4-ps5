# Meta 185 — HLE `strcat` compartilhado PS4/PS5

## Objetivo
Implementar o HLE de `strcat` e resolver o NID `Ls4tzzhimqQ` nos dois perfis-alvo (CUSA47783/Orbis e PPSA21703/Prospero).

## Evidência da Meta 184
- PS4: 167/830 imports resolvidos; o relatório mostra `Ls4tzzhimqQ#q#o` pendente. O catálogo aerolib identifica `Ls4tzzhimqQ` como `strcat`.
- PS5: 174/664 imports resolvidos; o relatório mostra `Ls4tzzhimqQ#j#j` pendente, também identificado como `strcat`.
- Cobertura de instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- `ctest`: 5/5 aprovados.

## Critérios
- Concatenar a string fonte no fim do destino, terminar com NUL e retornar o ponteiro de destino segundo ABI C.
- Mapear o mesmo NID para PS4 e PS5; testar conteúdo, retorno e os dois perfis.
- Rodar build, `ctest`, coverage e builds gerados PS4/PS5.

> Meta criada antes das alterações e do próximo push.

## Resultado
- `strcat` HLE concatena a origem ao destino em memória guest, mantém a terminação NUL e retorna o destino; há limite de leitura de 64 KiB.
- NID `Ls4tzzhimqQ` registrado e reconhecido nos perfis Orbis PS4 e Prospero PS5.
- PS4: 168/830 NIDs (antes 167), cobertura de instruções 614/627 (97,9266%).
- PS5: 175/664 NIDs (antes 174), cobertura de instruções 420.290/435.231 (96,5671%).
- Build principal, `ctest` 5/5 e builds nativos gerados para os dois jogos concluídos.
