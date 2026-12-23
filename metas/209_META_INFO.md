# Meta 209 — Aritmética VEX empacotada de 128 bits

## Objetivo
Traduzir VADDPS, VMULPS, VSUBPS e VDIVPS com registradores e memória relativa a RIP.

## Evidência
O inicializador PS5 alcançou VMULPS em 0x13A91A5 após a Meta 208. A tradução termina antes dessa instrução e desbalanceia a pilha.

## Critérios
Validar os três operandos e endereços RIP, testar emissão, compilar e executar os dois alvos.
