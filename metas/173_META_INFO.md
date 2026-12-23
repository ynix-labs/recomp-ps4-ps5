# Meta 173 — Contexto de imports com NID não resolvido

## Objetivo
Expor a distribuição de NIDs pendentes por índices de módulo e biblioteca para priorizar stubs HLE PS5 com base no grupo de imports real.

## Medição inicial
- PPSA21703: 128/664 imports resolvidos; 536 pendentes.
- Os nomes pendentes aparecem como NID opaco com sufixo `#library#module`; a saída atual não resume esses grupos.

## Escopo
1. Adicionar ao relatório de coverage contagem de NIDs resolvidos e pendentes por par `(module_index, library_index)`.
2. Mostrar os grupos pendentes mais frequentes no CLI, mantendo NIDs individuais disponíveis.
3. Testar agrupamento, rodar build/ctest e medir PPSA21703 para selecionar uma meta HLE seguinte.
