# Meta 170 — Lifter para MOVBE (`0F 38 F0/F1`)

## Objetivo
Implementar as formas MOVBE de load/store de inteiro observadas como principal lacuna `0F 38` em PPSA21703.

## Medição inicial
- Coverage PPSA21703: 35.564 instruções desconhecidas em 464.792 examinadas (92,3484%).
- `0F 38 F0`: 1.347 ocorrências entre os inícios desconhecidos; 1.139 têm prefixo imediato `66` no scan bruto.

## Escopo
1. Decodificar MOVBE load (`F0`) e store (`F1`) com prefixos de tamanho de operando e REX.W.
2. Emitir byte swap para 16/32/64 bits, lendo/escrevendo memória guest.
3. Testar modos registro/memória permitidos, rodar build/ctest e comparar PPSA21703.
