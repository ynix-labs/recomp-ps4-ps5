# Status — Meta 418

## Estado: Em andamento

- [x] Capturar o destino vtable `0x3D280` na chamada em `0x2942B`.
- [x] Confirmar `this=0x280E460` e vtable `0x4F0F10`.
- [x] Executar preflight de `0x3D280` no ELF real (34 instruções até `0x3D2DC`).
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 417 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x2A3DA` e parou em `Unresolved CallMemDisp` em `0x2942B`, destino `0x3D280`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
