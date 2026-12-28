# Meta 422 — Registrar o destino vtable `0x1BA6B0` da chamada em `0x3D0EE`

## Objetivo

Registrar e validar o destino guest `0x1BA6B0` observado na chamada virtual em `0x3D0EE`, avançando o startup até a rotina principal do Limbo.

## Evidências

- A Meta 421 registrou `0x3D0D0`; o runtime ultrapassou a chamada em `0x29D95`.
- O bloqueio atual é `Unresolved CallMemDisp at 0x3D0EE`, com `this=0x172E240`, vtable base `0x502DF0` e destino guest `0x1BA6B0`.
- Preflight de `0x1BA6B0`: 156 instruções decodificadas até `0x1BA89B`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x1BA6B0` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
