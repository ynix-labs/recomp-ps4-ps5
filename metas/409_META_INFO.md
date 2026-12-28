# Meta 409 — Registrar o destino vtable `0x48CC0` da chamada em `0x46DF8`

## Objetivo

Registrar e validar o destino guest `0x48CC0` observado na chamada vtable em `0x46DF8`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 408, o runtime passou pela chamada vtable em `0x395B5`, destino `0x3ADF0`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x46DF8`, com `this=0x2802520`, vtable `0x4F1710` e destino guest `0x48CC0`.
- O preflight do ELF em `0x48CC0` decodifica uma instrução.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x48CC0` e a slot da vtable `0x4F1710` no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
