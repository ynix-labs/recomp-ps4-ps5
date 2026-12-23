# Meta 197 — MOV imediato de 16 bits relativo a RIP

## Objetivo
Corrigir a leitura de `66 C7 /0` com imediato de 16 bits para preservar o alinhamento do código guest.

## Evidência inicial
- O PS5 ainda encerra em `sub_7abe60`, cuja sequência contém `66 C7 05 disp32 imm16` em `0x7ABE80`.
- O decoder consome quatro bytes de imediato nessa forma, deslocando a próxima instrução.
- O mesmo decoder é usado nos dois perfis.

## Critérios
- Consumir dois bytes de imediato com prefixo `66` sem REX.W.
- Calcular o endereço RIP relativo ao fim da instrução e testar a sequência.
- Validar `ctest`, coverage e builds PS4/PS5.

> Meta criada antes da implementação e do próximo push.

## Resultado
- `66 C7 /0` com operando de 16 bits consome dois bytes de imediato, inclusive na forma RIP relativa.
- `ctest` 5/5 e builds PS4/PS5 passaram. Coverage atingiu 98,3974% no PS4 e 96,7433% no PS5.
- Os executáveis ainda encerram na inicialização. O PS5 avançou até uma leitura de endereço inválido em `sub_10`, após a sequência corrigida.
