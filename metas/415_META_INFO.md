# Meta 415 — Registrar o destino vtable `0x3DF90` da chamada em `0x3DAF2`

## Objetivo

Registrar e validar o destino guest `0x3DF90` observado na chamada vtable em `0x3DAF2`, seguindo a correção de `SHR AL, 1`.

## Evidências

- A Meta 414 implementou `SHR AL, 1` para os bytes `D0 E8` em `0x23D795`; o preflight da região agora decodifica até `0x23D797`.
- Build canônica terminou com código 0 e CTest passou 6/6.
- O runtime avançou além da chamada inválida em `0x23D796` e agora registra `Unresolved CallMemDisp at 0x3DAF2`, com `this=0x280E3B0`, vtable base `0x4F0F80` e destino guest `0x3DF90`.
- Preflight de `0x3DF90`: 36 instruções decodificadas até `0x3DFF5`.
- Ainda não houve submit GNM ou flip.

## Critérios

- Confirmar o destino `0x3DF90` e a chamada vtable a partir de `0x3DAF2`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
