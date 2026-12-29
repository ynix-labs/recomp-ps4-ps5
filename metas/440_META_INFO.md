# Meta 440 — Registrar o destino vtable `0x1BD6E0` da chamada em `0x1A452A`

## Objetivo

Registrar o próximo destino vtable observado no startup de Limbo e medir o avanço do runtime após a segunda chamada ao setup de pixel shader.

## Evidências

- A Meta 439 registrou `0x1BCB10`; build canônica e CTest passaram.
- O runtime chegou a `HLE=517`, com `sceGnmSetPsShader` chamado duas vezes.
- A execução parou em `Unresolved CallMemDisp at 0x1A452A`, com `this=0x16A42D0`, vtable `0x503090` e destino guest `0x1BD6E0`.

## Critérios

- Adicionar `0x1BD6E0` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
