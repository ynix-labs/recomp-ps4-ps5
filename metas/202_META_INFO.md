# Meta 202 — MOVZX relativo a RIP

## Objetivo
Decodificar MOVZX de byte e palavra com origem RIP relativa.

## Evidência
O PS5 chega a sub_4893d0 e encontra 0F B6 05 disp32 em 0x489650. A forma não é reconhecida e os bytes seguintes são interpretados fora de alinhamento. O lifter é compartilhado com PS4.

## Critérios
Calcular o endereço após disp32, carregar sem sinal e testar as duas larguras. Validar testes, builds e execução dos dois jogos.
