# Meta 190 — HLE `__isfinitef` PS4/PS5

## Objetivo
Implementar o predicado float `__isfinitef` e resolver o NID `Q8pvJimUWis` nos imports dos jogos PS4 e PS5.

## Evidência da medição inicial
- PS4: 173/830 NIDs; `Q8pvJimUWis#q#o` pendente.
- PS5: 180/664 NIDs; `Q8pvJimUWis#j#j` pendente.
- A tabela aerolib identifica o NID como `__isfinitef`; o runtime já possui HLEs adjacentes `__isnanf` e `__isinff`.
- `ctest`: 5/5 aprovados.

## Critérios
- Ler o argumento float em XMM0 e retornar 1 para valores finitos, 0 para infinito/NaN.
- Testar finito, infinito e NaN; validar os mapeamentos PS4/PS5.
- Medir coverage e compilar os dois projetos gerados.

> Meta criada antes das alterações e do próximo push.

## Resultado
- HLE `__isfinitef` verifica o float de XMM0 e retorna 1 apenas para valor finito.
- NID `Q8pvJimUWis` resolvido nos dois perfis; PS4: 174/830 NIDs, PS5: 181/664.
- Cobertura de instruções: PS4 614/627 (97,9266%); PS5 420.290/435.231 (96,5671%).
- Build principal, `ctest` 5/5 e builds gerados PS4/PS5 concluídos.
