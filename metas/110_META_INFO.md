# Meta 110 — Preservar Library/Module nos Imports ELF

## Objetivo
Reter os IDs codificados de biblioteca e módulo junto ao NID importado e expô-los no relatório de coverage, para inspeção contextual dos candidatos PS5.

## Escopo
1. Decodificar/armazenar IDs library/module de símbolos importados sem descartar o sufixo ELF.
2. Expor o contexto nos símbolos e contar imports com IDs válidos.
3. Testar IDs conhecidos e medir coverage/contexto no ELF PS5.
