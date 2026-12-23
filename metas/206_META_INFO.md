# Meta 206 — VSHUFPS entre registradores

## Objetivo
Decodificar e emitir VSHUFPS de 128 bits entre registradores com três operandos.

## Evidência
O inicializador PS5 chama sub_13a8c10, cuja tradução termina em 0x13A909E antes de VSHUFPS. A função retorna sem restaurar RBX e corrompe o índice do inicializador.

## Critérios
Validar a seleção das quatro pistas, inclusive registradores sobrepostos, com testes de emissão, compilar e executar os dois alvos.
