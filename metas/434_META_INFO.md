# Meta 434 — Registrar o destino vtable `0x1BD200` da chamada em `0x1A44E0`

## Objetivo

Registrar o próximo destino vtable observado no startup de Limbo e validar o avanço da execução canônica.

## Evidências

- A Meta 433 encaminhou `0x2EA970` e o runtime avançou além de `0x1A6A30`.
- A execução agora para em `Unresolved CallMemDisp at 0x1A44E0`, com `this=0x16A42D0`, vtable `0x503090` e destino guest `0x1BD200`.
- O resumo registra 516 chamadas HLE e nenhuma syscall desconhecida.

## Critérios

- Adicionar `0x1BD200` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
