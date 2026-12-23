# Meta 203 — Chamadas diretas a thunks PLT

## Objetivo
Resolver chamadas diretas a entradas PLT que saltam para slots de importação HLE conhecidos.

## Evidência
O PS5 permanece em CPU dentro de sub_4893d0. A emissão omite chamadas a 0x1C30450 e 0x1C30460. Esses thunks FF 25 apontam aos slots 0x20DB100 e 0x20DB108, associados a __cxa_guard_acquire e __cxa_guard_release já presentes no resolvedor. A omissão impede a inicialização estática.

## Critérios
Associar o endereço do thunk ao stub HLE do slot, preservar destinos existentes e testar a emissão. Validar os dois jogos.
