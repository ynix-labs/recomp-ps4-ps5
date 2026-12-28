# Meta 412 — Registrar o destino vtable `0x3D8B0` da chamada em `0x6D5C6`

## Objetivo

Registrar e validar o destino guest `0x3D8B0` observado na chamada vtable em `0x6D5C6`, após a inicialização dos serviços de diálogo.

## Evidências

- A Meta 411 mapeou `uoUpLGNkygk` como `sceCommonDialogInitialize`; o runtime chamou esse HLE, além de `sceErrorDialogInitialize` e `sceNpCommerceDialogInitialize`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x6D5C6`, com `this=0x280E3B0`, vtable base `0x4F0F80` e destino guest `0x3D8B0`.
- HLE=514, syscalls desconhecidas=0 e ainda não houve submit GNM ou flip.
- O preflight do ELF em `0x3D8B0` encontra 62 instruções desconhecidas e alcança `0x3D90C`; a seed permitirá examinar o caminho efetivamente executado.

## Critérios

- Confirmar o destino `0x3D8B0` e a chamada vtable a partir de `0x6D5C6`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
