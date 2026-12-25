# Meta 270 — Diagnóstico do ponteiro inválido de `Config` no Limbo

## Objetivo
Identificar a origem do argumento inválido encaminhado a `scec_strlen` durante o startup do Limbo.

## Escopo
- Reproduzir o acesso inválido no executável recompilado.
- Rastrear o endereço e os objetos de string/sequência que alimentam `sub_189720`.
- Registrar a correção necessária em uma meta independente.

## Critério de conclusão
O ponteiro `/libexec` é rastreado até sua origem, o fluxo anterior que deixou a sequência vazia é identificado e a correção fica registrada em uma meta própria.
