# Status — Meta 410

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x18AEF0` na chamada em `0x196A82`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x18AEF0`.
- [x] Confirmar no código gerado o deslocamento da slot `0x10` (endereço `0x500670`).
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x18AEF0`: 40 instruções decodificadas, até `0x18AF35`.
- Build canônica: código de saída 0. CTest: 6/6 passaram.
- Runtime: a chamada em `0x196A82` foi ultrapassada; o contador de alvos indiretos sem registro caiu para 0. O novo bloqueio é `Unresolved import uoUpLGNkygk#W#W` no slot `0x511170`.
- Ainda sem submit GNM, flip ou primeiro frame.
