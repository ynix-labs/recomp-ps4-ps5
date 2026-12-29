# Meta 433 — Registrar o destino vtable `0x2EA970` da chamada em `0x1A6A30`

## Objetivo

Registrar e validar o destino vtable observado depois da inicialização GNM sem parâmetros.

## Evidências

- A Meta 432 mapeou `sceGnmDrawInitDefaultHardwareState175`; o runtime chamou o handler e avançou.
- O bloqueio atual é `Unresolved CallMemDisp at 0x1A6A30`, com `this=0x16A3620`, vtable `0x502AC0` e destino guest `0x2EA970`.
- Preflight do ELF decodifica 1 instrução no destino `0x2EA970`.

## Critérios

- Registrar `0x2EA970` no manifesto cumulativo e teste de encaminhamento de seeds.
- Passar teste de tools e preflight do destino.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
