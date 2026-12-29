# Meta 443 — Registrar o destino vtable `0x1BCCD0` da chamada em `0x1A4576`

## Objetivo

Registrar o próximo destino vtable observado no startup do Limbo e medir o avanço da execução canônica.

## Evidências

- A Meta 442 registrou `0x1BDD10`; build canônica e CTest passaram.
- O runtime parou em `Unresolved CallMemDisp at 0x1A4576`, com `this=0x16A42D0`, vtable `0x503090` e destino guest `0x1BCCD0`.
- O resumo registra `HLE=517`, nenhuma syscall desconhecida e duas chamadas a `sceGnmSetPsShader`.

## Critérios

- Adicionar `0x1BCCD0` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.

## Resultado

Meta concluída: build canônica e CTest passaram; o runtime avançou de `0x1A4576 → 0x1BCCD0` até `0x1A458D → 0x1BD7C0`. Ainda não houve submit GNM, flip ou primeiro frame.
