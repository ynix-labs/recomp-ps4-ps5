# Meta 201 — Operações VEX relativas a RIP

## Objetivo
Evitar que a função de inicialização seja truncada ao encontrar VBROADCASTSS e gravações VMOV relativas a RIP.

## Evidência
No PS5, sub_4893d0 contém C4 E2 79 18 05 disp32 após o prólogo e VMOVUPS para RIP logo adiante. O decoder encerrava a função nessas instruções, deixando a pilha e R14 alterados. O decoder é compartilhado com PS4.

## Critérios
Decodificar o endereço ao fim da instrução, replicar os 32 bits de VBROADCASTSS nas quatro lanes XMM e emitir gravações VMOV. Testar e validar ambos os builds e a inicialização.
