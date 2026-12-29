# Meta 430 — Registrar o destino vtable `0x1BBEA0` da chamada em `0x1A56C0`

## Objetivo

Registrar o alvo vtable observado após o runtime passar por `0x39D20` e medir o próximo avanço do Limbo.

## Evidências

- A Meta 429 avançou o runtime pela chamada em `0x1B0EC → 0x39D20`.
- O runtime parou em `Unresolved CallMemDisp at 0x1A56C0`, com `this=0x16A42D0`, vtable `0x503090` e destino `0x1BBEA0`.
- Preflight do ELF real decodifica 90 instruções desde `0x1BBEA0` até `0x1BBF7A`.

## Critérios

- Registrar `0x1BBEA0` no manifesto cumulativo e atualizar o teste de encaminhamento.
- Passar o teste direcionado e validar o destino por preflight.
- Regenerar/compilar a build canônica, executar Limbo e anotar o próximo bloqueio ou evidência gráfica.
- Atualizar a documentação e publicar a meta no GitHub.
