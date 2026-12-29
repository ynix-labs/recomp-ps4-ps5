# Meta 441 — Registrar o destino vtable `0x1BE520` da chamada em `0x1A453D`

## Objetivo

Registrar o próximo destino vtable observado no startup do Limbo e medir o avanço da execução canônica.

## Evidências

- A Meta 440 registrou `0x1BD6E0`; build canônica e CTest passaram.
- O runtime parou em `Unresolved CallMemDisp at 0x1A453D`, com `this=0x16A42D0`, vtable `0x503090` e destino guest `0x1BE520`.
- O resumo registra `HLE=517`, nenhuma syscall desconhecida e duas chamadas a `sceGnmSetPsShader`.

## Critérios

- Adicionar `0x1BE520` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
