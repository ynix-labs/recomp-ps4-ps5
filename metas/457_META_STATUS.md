# Status — Meta 457

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x25042` e identificar o destino `0x3E010`.
- [x] Confirmar o destino executado em runtime e incluí-lo no manifesto cumulativo e no teste de encaminhamento.
- [x] Rodar os testes de ferramentas (14/14), CTest (6/6) e compilar a build canônica (`limbo: 0`).
- [x] Executar Limbo: passou pelo caminho até `0x25042 → 0x3E010`.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 456: CTest 6/6; build canônica código 0; runtime passou por `0x3A57F → 0x3A5C8`.
- Runtime atual: `HLE=517`, `syscalls desconhecidas=0`, um alvo indireto sem registro em `0x25042 → 0x3E010`.
- Resultado: `0x3E010` não gerou mais bloqueio. O runtime avançou até `Unresolved CallMemDisp` em `0x244766`, destino `0x2447C0`, `this=0x505600`, vtable `0x0`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
