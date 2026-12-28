# Meta 421 — Registrar o destino vtable `0x3D0D0` da chamada em `0x29D95`

## Objetivo

Registrar e validar o destino guest `0x3D0D0` observado na chamada virtual em `0x29D95`, para avançar a inicialização do Limbo.

## Evidências

- A Meta 420 registrou `0x3D1A0`; o runtime ultrapassou a chamada em `0x29987`.
- O bloqueio atual é `Unresolved CallMemDisp at 0x29D95`, com `this=0x280E460`, vtable base `0x4F0F10` e destino guest `0x3D0D0`.
- Preflight de `0x3D0D0`: 20 instruções decodificadas até `0x3D0FA`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x3D0D0` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
