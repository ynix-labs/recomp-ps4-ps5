# Meta 229 — Recursão em thunk de importação

## Objetivo
Impedir que slots de importação não resolvidos recursivamente chamem o próprio thunk. Direcionar imports conhecidos ao HLE e informar o NID dos desconhecidos.

## Evidência
GDB mostra stack overflow repetindo sub_17560f0 no PS4. O slot 0x1C61020 contém o thunk e importa wAKZ-det+yo#O#P.

## Critérios
Testar emissão para imports conhecidos e desconhecidos, compilar e executar o PS4 regenerado.
