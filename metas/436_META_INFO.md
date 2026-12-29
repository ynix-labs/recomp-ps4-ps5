# Meta 436 — Registrar o alvo `0x1BDBD0` do salto em `0x1BD695`

## Objetivo

Registrar o destino do salto indireto observado depois de `0x1BDD70` e medir o próximo avanço do startup de Limbo.

## Evidências

- A Meta 435 registrou `0x1BDD70`; a build canônica e CTest passaram.
- O runtime passou pelo salto em `0x1BD28D` e parou em `Unresolved CallReg at 0x1BD695`, destino guest `0x1BDBD0`.
- O resumo registra 516 chamadas HLE e nenhuma syscall desconhecida.

## Critérios

- Adicionar `0x1BDBD0` ao manifesto cumulativo e ao teste de encaminhamento.
- Passar os testes direcionados e CTest.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência de submit/flip.
- Atualizar a documentação e publicar no GitHub.
