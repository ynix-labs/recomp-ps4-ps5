# Status — Meta 399

## Estado: Concluída (100%)

- [x] Capturar o destino guest `0x1B7980` na chamada em `0x3B919`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B7980`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B7980`: 48 instruções decodificadas, até `0x1B7A0A`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x3B919` e parou em `Unresolved CallMemDisp` em `0x1940A4`, destino vtable `0x1B9B50`, com `this=0x171EDB0` e vtable `0x502D80`.
- HLE=510; syscalls desconhecidas=0; ainda sem submit GNM, flip ou primeiro frame.
