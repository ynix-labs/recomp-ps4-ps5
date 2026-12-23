# Meta 233 — Canário PS4 e inicialização de mutex PS5

## Objetivo
Diagnosticar a falha real do canário PS4 e atender _Mtx_init no PS5.

## Evidência
Ambos os builds executam e param em __stack_chk_fail e _Mtx_init, respectivamente.

## Critérios
Isolar a divergência do canário sem desativar a verificação. Testar inicialização do mutex.
