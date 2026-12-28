# Status — Meta 420

## Estado: Em andamento

- [x] Capturar o destino vtable `0x3D1A0` na chamada em `0x29987`.
- [x] Confirmar `this=0x280E4A0` e vtable `0x4F0F10`.
- [x] Executar preflight de `0x3D1A0` no ELF real (49 instruções até `0x3D221`).
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 419 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou a falha em `0x29878` e parou em `Unresolved CallMemDisp` em `0x29987`, destino `0x3D1A0`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
