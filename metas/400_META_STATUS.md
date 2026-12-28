# Status — Meta 400

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1B9B50` na chamada em `0x1940A4`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B9B50`.
- [x] Validar o destino guest `0x1B9B50` no ELF e gerar `sub_1b9b50`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B9B50`: três instruções decodificadas, até `0x1B9B59`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: o destino vtable `0x1B9B50` foi gerado; o processo avançou e parou em `Unresolved CallMemDisp` em `0x1B92D0`, destino `0x1B9BF0`, com `this=0x171EDB0` e vtable `0x502D80`.
- Ainda sem submit GNM, flip ou primeiro frame.
