# Meta 417 — Registrar o destino vtable `0x3D360` da chamada em `0x2A3DA`

## Objetivo

Registrar e validar o destino guest `0x3D360` observado na chamada virtual em `0x2A3DA`, para avançar a inicialização do Limbo.

## Evidências

- A Meta 416 registrou `0x2F45F0`; o runtime ultrapassou a chamada em `0x2A3CA`.
- O bloqueio atual é `Unresolved CallMemDisp at 0x2A3DA`, com `this=0x280E460`, vtable base `0x4F0F10` e destino guest `0x3D360`.
- Preflight de `0x3D360`: 73 instruções decodificadas até `0x3D3F4`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x3D360` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
