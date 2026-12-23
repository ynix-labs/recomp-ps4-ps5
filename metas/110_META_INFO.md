# Meta 110 — Preservar Library/Module nos Imports ELF

## Objetivo
Reter a biblioteca e o módulo importados junto ao NID ao carregar `PT_SCE_DYNLIBDATA`, permitindo validar os NIDs candidatos do PS5 pelo contexto real da importação.

## Escopo
1. Decodificar/armazenar IDs library/module de símbolos importados sem descartar o sufixo ELF.
2. Expor o contexto nos símbolos carregados e usar esse contexto durante resolução.
3. Testar IDs conhecidos e medir novamente NIDs resolvidos no ELF PS5.
