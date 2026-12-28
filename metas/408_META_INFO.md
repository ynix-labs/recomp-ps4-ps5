# Meta 408 — Registrar o destino vtable `0x3ADF0` da chamada em `0x395B5`

## Objetivo

Registrar e validar o destino guest `0x3ADF0` observado na chamada vtable em `0x395B5`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 407, o runtime passou pelo destino alternativo `0x1B919E` do salto em `0x1B919C`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x395B5`, com `this=0x2804670`, vtable `0x4F0B40` e destino guest `0x3ADF0`.
- O preflight do ELF em `0x3ADF0` decodifica 69 instruções até `0x3AEE8`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x3ADF0` e a slot da vtable `0x4F0B40` no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
