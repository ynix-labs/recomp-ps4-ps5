# Meta 174 — Nomear contextos de NID via `.sce_dynlib_data`

## Objetivo
Associar os índices de módulo/biblioteca dos imports pendentes a nomes extraídos do ELF, para selecionar stubs HLE PS5 por PRX real.

## Medição inicial
- PPSA21703 tem 536 NIDs não resolvidos em 664 imports.
- Os maiores grupos pendentes são 35/35 (97), 13/36 (68) e 30/30 (68); o relatório ainda mostra só índices.

## Escopo
1. Ler tabelas de módulos e bibliotecas do `.sce_dynlib_data` sem assumir que os índices são iguais à ordem de `DT_NEEDED`.
2. Expor nomes associados no relatório de coverage.
3. Testar parse de índices/tabelas, rodar build/ctest e medir PPSA21703 para definir uma HLE pequena.
