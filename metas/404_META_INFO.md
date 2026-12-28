# Meta 404 — Registrar o destino vtable `0x1B93E0` da chamada em `0x1A85FB`

## Objetivo

Registrar e validar o destino guest `0x1B93E0` observado na chamada vtable em `0x1A85FB`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 403, o runtime passou pela chamada em `0x1A64C5`, destino `0x1A8590`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1A85FB`, com `this=0x171DB50`, vtable `0x502D10` e destino guest `0x1B93E0`.
- O preflight do ELF em `0x1B93E0` decodifica duas instruções até `0x1B93E7`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x1B93E0` e a slot da vtable `0x502D10` no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
