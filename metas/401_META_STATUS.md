# Status — Meta 401

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1B9BF0` na chamada em `0x1B92D0`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B9BF0`.
- [x] Validar o destino guest `0x1B9BF0` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B9BF0`: 134 instruções decodificadas, até `0x1B9DA5`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x1B92D0` e parou em `Unresolved CallMemDisp` em `0x1A633E`, destino vtable `0x1A6480`, com `this=0x2642850` e vtable `0x502980`.
- Ainda sem submit GNM, flip ou primeiro frame.
