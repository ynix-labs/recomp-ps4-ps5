# Meta 214 — VMOV de 256 bits

## Objetivo
Preservar as duas metades de YMM em movimentos VMOVUPS/UPD e VMOVAPS/APD.

## Evidência
O callback PS5 grava YMM na pilha em 0x13A9248. O decoder atual interpreta a gravação como 16 bytes, perdendo a metade superior.

## Critérios
Testar movimentos e endereços de memória, executar ctest e repetir o preflight.
