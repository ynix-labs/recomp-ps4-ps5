# Meta 459 — Registrar o destino `0x245DF0` da vtable `0x506E70`

## Objetivo

Adicionar o alvo `0x245DF0` do `CallMemDisp` em `0x2448B2` ao conjunto de funções iniciais recompiladas do Limbo.

## Evidência

- A Meta 458 adicionou `0x2447C0`; testes de ferramentas passaram 14/14, CTest passou 6/6 e a build canônica compilou.
- O runtime passou pelo callsite `0x244766` e parou em `0x2448B2`, destino `0x245DF0`, objeto `0x2633728`, vtable `0x506E70`.
- O dump registrou os demais slots acessíveis dessa vtable para possível avanço em lote se o dispatch seguir a mesma tabela.

## Critérios

- Registrar `0x245DF0` no manifesto cumulativo e no teste de encaminhamento.
- Rodar testes, regenerar/compilar a build canônica e executar Limbo.
- Registrar o próximo bloqueio, atualizar documentação e publicar a meta no GitHub.
