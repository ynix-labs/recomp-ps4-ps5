# Meta 420 — Registrar o destino vtable `0x3D1A0` da chamada em `0x29987`

## Objetivo

Registrar e validar o destino guest `0x3D1A0` observado na chamada virtual em `0x29987`, para avançar a inicialização do Limbo.

## Evidências

- A Meta 419 implementou `OR r64, r/m64`; o preflight deixou de marcar `0x29865` como desconhecido e o runtime ultrapassou a leitura inválida em `0x29878`.
- O bloqueio atual é `Unresolved CallMemDisp at 0x29987`, com `this=0x280E4A0`, vtable base `0x4F0F10` e destino guest `0x3D1A0`.
- Preflight de `0x3D1A0`: 49 instruções decodificadas até `0x3D221`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x3D1A0` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
