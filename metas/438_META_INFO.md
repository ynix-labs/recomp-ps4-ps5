# Meta 438 — Registrar o destino vtable `0x1BCA30` da chamada em `0x1A44FD`

## Objetivo

Registrar o próximo destino vtable observado no startup do Limbo e medir o avanço da execução canônica.

## Evidências

- A Meta 437 registrou `0x1BC960`; a build canônica e CTest passaram.
- O runtime passou pela chamada em `0x1A44F0` e parou em `Unresolved CallMemDisp at 0x1A44FD`, com `this=0x16A42D0`, vtable `0x503090` e destino guest `0x1BCA30`.
- O resumo registra 516 chamadas HLE e nenhuma syscall desconhecida.

## Critérios

- Adicionar `0x1BCA30` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
