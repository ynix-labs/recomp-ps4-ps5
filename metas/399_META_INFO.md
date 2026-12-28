# Meta 399 — Registrar o destino guest `0x1B7980` da chamada em `0x3B919`

## Objetivo

Registrar e validar o destino guest `0x1B7980` observado na chamada indireta em `0x3B919`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 398, o runtime passou pela chamada em `0x68471` para `0x3B980`.
- O próximo diagnóstico é `Unresolved CallReg at 0x3B919`, destino guest `0x1B7980`.
- O preflight do ELF em `0x1B7980` decodifica 48 instruções até `0x1B7A0A`.
- A sessão registrou HLE=510 e zero syscalls desconhecidas, mas nenhum submit GNM ou flip.

## Critérios

- Confirmar que `0x1B7980` é código guest válido e identificar a chamada que o alcança.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
