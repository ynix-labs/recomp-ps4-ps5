# Status — Meta 409

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x48CC0` na chamada em `0x46DF8`.
- [x] Executar preflight no endereço guest `0x48CC0`.
- [x] Validar o destino guest `0x48CC0` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x48CC0`: uma instrução decodificada.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou por `0x46DF8` e avançou até `Unresolved CallMemDisp` em `0x196A82`, destino vtable `0x18AEF0`, com `this=0x165D010`, vtable `0x500660` e HLE=511.
- Ainda sem submit GNM, flip ou primeiro frame.
