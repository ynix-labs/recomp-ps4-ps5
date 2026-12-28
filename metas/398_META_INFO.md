# Meta 398 — Registrar o destino guest `0x3B980` da chamada em `0x68471`

## Objetivo

Registrar e validar o destino guest `0x3B980` observado na chamada indireta em `0x68471`, para o Limbo avançar até o próximo evento de inicialização ou gráfico.

## Evidências iniciais

- Após a Meta 397, o runtime passou pela chamada virtual em `0x1B92D0` e parou em `Unresolved CallMemDisp at 0x68471`.
- O diagnóstico aponta o destino guest `0x3B980`.
- O preflight do ELF em `0x3B980` decodifica 166 instruções até `0x3BC1D`.
- A última sessão não registrou submit GNM nem flip; o primeiro frame continua pendente.

## Critérios

- Confirmar que `0x3B980` é código guest válido e identificar o contexto da chamada em `0x68471`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
