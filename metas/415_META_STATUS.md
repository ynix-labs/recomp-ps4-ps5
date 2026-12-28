# Status — Meta 415

## Estado: Em andamento

- [x] Capturar o destino vtable `0x3DF90` na chamada em `0x3DAF2`.
- [x] Confirmar `this=0x280E3B0` e vtable `0x4F0F80`.
- [x] Executar preflight de `0x3DF90` no ELF real.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Runtime após a Meta 414: `Unresolved CallMemDisp` em `0x3DAF2`, destino `0x3DF90`, HLE=514, syscalls desconhecidas=0.
- Preflight: 36 instruções decodificadas até `0x3DFF5`.
- Ainda sem submit GNM, flip ou primeiro frame.
