# Meta 208 — Comparação de ponto flutuante relativa a RIP

## Objetivo
Traduzir VUCOMISS/VUCOMISD com operando de memória relativo a RIP e atualizar as flags de comparação.

## Evidência
Após a Meta 207, sub_13a8c10 termina em 0x13A90EB. A próxima instrução é VUCOMISS em 0x13A90EF. O retorno prematuro ainda desequilibra a pilha do inicializador.

## Critérios
Validar endereço RIP, operandos e flags de comparação, compilar os dois alvos e medir a execução.
