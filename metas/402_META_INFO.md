# Meta 402 — Registrar o destino vtable `0x1A6480` da chamada em `0x1A633E`

## Objetivo

Registrar e validar o destino guest `0x1A6480` observado na chamada vtable em `0x1A633E`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 401, o runtime passou pela chamada em `0x1B92D0`, destino `0x1B9BF0`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1A633E`, com `this=0x2642850`, vtable `0x502980` e destino guest `0x1A6480`.
- O preflight do ELF em `0x1A6480` decodifica 31 instruções até `0x1A64BA`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x1A6480` e a slot da vtable `0x502980` no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
