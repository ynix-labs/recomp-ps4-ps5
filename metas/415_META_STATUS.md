# Status — Meta 415

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x3DF90` na chamada em `0x3DAF2`.
- [x] Confirmar `this=0x280E3B0` e vtable `0x4F0F80`.
- [x] Executar preflight de `0x3DF90` no ELF real.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest (6/6) e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Runtime após a Meta 414: `Unresolved CallMemDisp` em `0x3DAF2`, destino `0x3DF90`, HLE=514, syscalls desconhecidas=0.
- Preflight: 36 instruções decodificadas até `0x3DFF5`.
- Ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- A seed `0x3DF90` foi adicionada ao manifesto cumulativo e ao teste da ferramenta.
- Build canônica concluída com código 0; CTest passou 6/6.
- Runtime não voltou a parar em `0x3DAF2`; avançou até outra chamada virtual não registrada em `0x2A3CA`, destino guest `0x2F45F0`, objeto `0x280E460`, vtable `0x4F0F10`.
- `sceVideoOutOpen`, `sceVideoOutAddFlipEvent`, `sceVideoOutSetBufferAttribute` e `sceVideoOutRegisterBuffers` foram executados. Ainda não há submit GNM, flip ou primeiro frame.
