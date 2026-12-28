# Status — Meta 398

## Estado: Concluída (100%)

- [x] Capturar o destino `0x3B980` na chamada indireta em `0x68471`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x3B980`.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x3B980`: 166 instruções decodificadas, até `0x3BC1D`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Cobertura: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- Runtime: passou por `0x68471` e parou em `Unresolved CallReg` em `0x3B919`, destino `0x1B7980`; HLE=510 e syscalls desconhecidas=0.
- Ainda sem submit GNM, flip ou primeiro frame.
