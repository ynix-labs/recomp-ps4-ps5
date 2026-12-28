# Status — Meta 422

## Estado: Em andamento

- [x] Capturar o destino vtable `0x1BA6B0` na chamada em `0x3D0EE`.
- [x] Confirmar `this=0x172E240` e vtable `0x502DF0`.
- [x] Executar preflight de `0x1BA6B0` no ELF real (156 instruções até `0x1BA89B`).
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 421 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x29D95` e parou em `Unresolved CallMemDisp` em `0x3D0EE`, destino `0x1BA6B0`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
