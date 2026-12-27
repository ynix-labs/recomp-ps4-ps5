# Meta 373 — Resolver `sceKernelDebugRaiseException` do Limbo

## Objetivo

Mapear o NID `OMDRKKAZ8I4` para `sceKernelDebugRaiseException`, registrar o código e retornar ao guest.

## Evidência

- A Meta 372 registrou e gerou o destino guest `0x5BE6A0`; a build canônica passou e CTest ficou 6/6.
- O runtime ultrapassou o destino e parou em `Unresolved import OMDRKKAZ8I4#A#B` no slot `0x6285F8`, com código `2684485640` (`0xA0020008`).
- O rastreamento do Limbo mostra a chamada por `sub_5BE6A0`, que pula ao import e termina sem `ud2` depois dele. O caminho precisa retornar para o guest.
- Depois de mapear o import e retornar zero, o Limbo passou por duas chamadas da API e alcançou uma nova falha de leitura em `guest_pc=0x5D614C`.

## Critérios

- Resolver o NID no perfil PS4 e testar o nome/NID.
- Cobrir o retorno zero em teste unitário.
- CTest 6/6 e build canônica do Limbo com código 0.
- Medir o runtime de novo e registrar o próximo bloqueio. Não declarar primeiro frame sem observação direta.
