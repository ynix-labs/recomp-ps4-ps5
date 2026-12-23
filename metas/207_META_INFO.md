# Meta 207 — VDPPs entre registradores

## Objetivo
Traduzir VDPPS de 128 bits com máscara de produtos e resultados.

## Evidência
O inicializador PS5 avança até 0x13A90CE e encontra VDPPs em 0x13A90D3. A tradução interrompida ainda deixa a pilha do callback desequilibrada.

## Critérios
Testar a decodificação e as máscaras, compilar, executar ctest e medir os dois jogos.
