# Meta 405 — Registrar o destino vtable `0x1A8BE0` da chamada em `0x1A8663`

## Objetivo

Registrar e validar o destino guest `0x1A8BE0` observado na chamada vtable em `0x1A8663`, e investigar a instrução incompleta encontrada ao percorrer esse bloco.

## Evidências iniciais

- Após a Meta 404, o runtime passou pela chamada em `0x1A85FB`, destino `0x1B93E0`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x1A8663`, com `this=0x26427B8`, vtable `0x501D60` e destino guest `0x1A8BE0`.
- O preflight do ELF em `0x1A8BE0` decodifica 66 instruções e encontra instrução incompleta em `0x1A8CA8`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar o destino `0x1A8BE0`, a slot da vtable `0x501D60` e a instrução incompleta no ELF.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds, se for código válido.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
