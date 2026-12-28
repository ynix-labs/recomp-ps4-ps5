# Status — Meta 412

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x3D8B0` na chamada em `0x6D5C6`.
- [x] Confirmar os dados do objeto (`this=0x280E3B0`) e a vtable `0x4F0F80`.
- [x] Executar preflight de `0x3D8B0` no ELF real.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Runtime: HLE=514, syscalls desconhecidas=0, um destino indireto sem registro em `0x6D5C6`.
- Preflight de `0x3D8B0`: 62 instruções desconhecidas, até `0x3D90C`.
- Runtime após a seed: avançou além da chamada em `0x6D5C6` e parou em `Unresolved JmpReg` em `0x213B2A`, destino `0x2140B7`.
- Ainda sem submit GNM, flip ou primeiro frame.
