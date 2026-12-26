# Meta 320 — Registrar o alvo vtable `0x30720`

## Objetivo
Registrar o alvo `0x30720` da chamada indireta em `0x2d0c7` e medir o próximo bloqueio reproduzível do Limbo.

## Evidência inicial
- Depois que `0x2fb60` foi semeado, o runtime passou pelo seu salto virtual e parou em `Unresolved CallMemDisp at 0x2D0C7`.
- O log identifica `this=0x23e0`, vtable `0x4f0480` e destino `0x30720`.
- O preflight isolado de `0x30720` decodifica 25 instruções até `0x30741`, mas ainda não há função `sub_30720` no C++ gerado.
- Após adicionar `0x30720` ao manifesto, o runtime passou por esse alvo e parou em `Unresolved CallMemDisp at 0x3074F`, destino `0x197CB0`.

## Escopo
Adicionar `0x30720` ao manifesto cumulativo, regenerar e compilar uma build do Limbo, então executar para confirmar a passagem e registrar o próximo bloqueio.

## Critérios de conclusão
- `0x30720` está emitido e o runtime passa pela chamada de `0x2d0c7`, apontando o próximo alvo com diagnóstico explícito.
- CTest e build única passam; cobertura e execução são registradas.
- Atualizar a documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
