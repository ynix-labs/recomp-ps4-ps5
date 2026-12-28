# Meta 400 — Registrar o destino vtable `0x1B9B50` da chamada em `0x1940A4`

## Objetivo

Registrar e validar o destino guest `0x1B9B50` observado na chamada vtable em `0x1940A4`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 399, o runtime passou pela chamada indireta em `0x3B919` para `0x1B7980`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1940A4`, com `this=0x171EDB0`, vtable `0x502D80` e destino guest `0x1B9B50`.
- O preflight do ELF em `0x1B9B50` decodifica três instruções até `0x1B9B59`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x1B9B50` e a slot da vtable `0x502D80` no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
