# Status — Meta 402

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1A6480` na chamada em `0x1A633E`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1A6480`.
- [x] Validar o destino guest `0x1A6480` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1A6480`: 31 instruções decodificadas, até `0x1A64BA`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x1A633E` e parou em `Unresolved CallMemDisp` em `0x1A64C5`, destino vtable `0x1A8590`, com `this=0x171ED30` e vtable `0x501D60`.
- Ainda sem submit GNM, flip ou primeiro frame.
