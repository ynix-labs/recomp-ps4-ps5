# Status — Meta 417

## Estado: Em andamento

- [x] Capturar o destino vtable `0x3D360` na chamada em `0x2A3DA`.
- [x] Confirmar `this=0x280E460` e vtable `0x4F0F10`.
- [x] Executar preflight de `0x3D360` no ELF real (73 instruções até `0x3D3F4`).
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 416 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x2A3CA` e parou em `Unresolved CallMemDisp` em `0x2A3DA`, destino `0x3D360`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
