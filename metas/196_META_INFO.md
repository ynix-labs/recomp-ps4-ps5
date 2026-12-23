# Meta 196 — CMP com memória relativa a RIP

## Objetivo
Decodificar `CMP r, [RIP+disp32]` para evitar o desalinhamento de instruções na inicialização.

## Evidência inicial
- PS5 encerra em `sub_7abe60` após executar código desalinhado de `sub_10`.
- Os bytes em `0x1E` do segmento executável incluem `48 3B 1D disp32`, que o Lifter marca como bytes desconhecidos.
- PS4 também apresenta opcode desconhecido `0x48 0x3B` em coverage.

## Critérios
- Decodificar o operando RIP relativo com a base no fim da instrução e emitir flags de comparação.
- Testar formas de 32 e 64 bits, deslocamento negativo e comprimento.
- Validar testes, coverage, builds e execução dos dois jogos.

> Meta criada antes da implementação e do próximo push.

## Resultado
- CMP RIP relativo implementado com flags de subtração e testes de 32 e 64 bits.
- `ctest` 5/5 e builds PS4/PS5 passaram. Coverage atingiu 98,3974% no PS4 e 96,5921% no PS5.
- A execução ainda encerra em ambos os jogos. No PS5, `sub_7abe60` apresenta outros operandos RIP relativos ainda desalinhados. A próxima meta deve corrigir essa sequência.
