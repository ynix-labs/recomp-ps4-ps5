# Status — Meta 408

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x3ADF0` na chamada em `0x395B5`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x3ADF0`.
- [x] Validar o destino guest `0x3ADF0` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x3ADF0`: 69 instruções decodificadas, até `0x3AEE8`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x395B5` e parou em `Unresolved CallMemDisp` em `0x46DF8`, destino vtable `0x48CC0`, com `this=0x2802520` e vtable `0x4F1710`.
- Ainda sem submit GNM, flip ou primeiro frame.
