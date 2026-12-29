# Status — Meta 459

## Estado: Concluída (100%)

- [x] Confirmar o `CallMemDisp` em `0x2448B2`, destino `0x245DF0`, vtable `0x506E70`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar testes de ferramentas (14/14), CTest (6/6) e build canônica (`limbo: 0`).
- [x] Executar Limbo: o dispatch passou e deixou zero alvos indiretos pendentes.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 458: tools 14/14; CTest 6/6; build canônica código 0; runtime passou por `0x244766 → 0x2447C0`.
- Runtime: `HLE=517`, syscalls desconhecidas=0; novo bloqueio `0x2448B2 → 0x245DF0`, vtable `0x506E70`.
- Resultado: `alvos indiretos sem registro=0`; novo erro de memória em `guest_pc=0x5B3016`, leitura `0xFFFFFFFFFFFFFFF8`, caller `0x1FF31E`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
