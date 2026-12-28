# Meta 416 — Registrar o destino vtable `0x2F45F0` da chamada em `0x2A3CA`

## Objetivo

Registrar e validar o destino guest `0x2F45F0` observado na chamada virtual em `0x2A3CA`, para avançar a inicialização do Limbo.

## Evidências

- Após a Meta 415, o runtime não voltou a parar em `0x3DAF2`.
- O runtime parou em `Unresolved CallMemDisp at 0x2A3CA`, com `this=0x280E460`, vtable base `0x4F0F10` e destino guest `0x2F45F0`.
- Preflight de `0x2F45F0`: 3 instruções decodificadas até `0x2F45F8`.
- A inicialização já chamou `sceVideoOutOpen`, `sceVideoOutAddFlipEvent`, `sceVideoOutSetBufferAttribute` e `sceVideoOutRegisterBuffers`; ainda não há submit GNM ou flip.

## Critérios

- Adicionar `0x2F45F0` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
