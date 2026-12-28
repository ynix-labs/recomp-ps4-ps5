# Meta 403 — Registrar o destino vtable `0x1A8590` da chamada em `0x1A64C5`

## Objetivo

Registrar e validar o destino guest `0x1A8590` observado na chamada vtable em `0x1A64C5`, e investigar a instrução incompleta reportada pelo preflight ao percorrer esse bloco.

## Evidências iniciais

- Após a Meta 402, o runtime passou pela chamada em `0x1A633E`, destino `0x1A6480`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1A64C5`, com `this=0x171ED30`, vtable `0x501D60` e destino guest `0x1A8590`.
- O preflight iniciado em `0x1A8590` decodifica 174 instruções e encontra instrução incompleta em `0x1A8793`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x1A8590`, a slot da vtable `0x501D60` e a instrução incompleta no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds, se for código válido.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
