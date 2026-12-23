# Meta 205 — VMOVLPS relativo a RIP

## Objetivo
Emitir a gravação dos 64 bits baixos de XMM para memória RIP relativa.

## Evidência
A instrumentação identificou sub_846aa0 deixando a pilha 24 bytes abaixo do esperado. O decoder interrompe a função em VMOVLPS RIP em 0x846D58. A comparação com objdump mostra que é a única forma ausente antes do primeiro retorno desse callback.

## Critérios
Decodificar VMOVLPS XMM para RIP, escrever oito bytes e testar o endereço. Validar os dois jogos.
