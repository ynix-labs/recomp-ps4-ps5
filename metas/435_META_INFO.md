# Meta 435 — Registrar o alvo `0x1BDD70` do salto em `0x1BD28D`

## Objetivo

Registrar o destino do salto indireto observado após a chamada virtual em `0x1A44E0` e medir o próximo avanço do startup de Limbo.

## Evidências

- A Meta 434 registrou `0x1BD200`; a build canônica e CTest passaram.
- O runtime passou pela chamada em `0x1A44E0` e parou em `Unresolved CallReg at 0x1BD28D`, com destino guest `0x1BDD70`.
- O resumo registra 516 chamadas HLE e nenhuma syscall desconhecida.

## Critérios

- Adicionar `0x1BDD70` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
