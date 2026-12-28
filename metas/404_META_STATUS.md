# Status — Meta 404

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1B93E0` na chamada em `0x1A85FB`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B93E0`.
- [x] Validar o destino guest `0x1B93E0` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B93E0`: duas instruções decodificadas, até `0x1B93E7`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x1A85FB` e parou em `Unresolved CallMemDisp` em `0x1A8663`, destino vtable `0x1A8BE0`, com `this=0x26427B8` e vtable `0x501D60`.
- Ainda sem submit GNM, flip ou primeiro frame.
