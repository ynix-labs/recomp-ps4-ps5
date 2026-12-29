# Status — Meta 456

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x3A57F` e identificar o destino `0x3A5C8`.
- [x] Verificar que o preflight decodifica 15 instruções até `0x3A790`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest (6/6) e compilar a build canônica (`limbo: 0`).
- [x] Executar Limbo e registrar o próximo bloqueio em `0x25042 → 0x3E010`.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 455: 51 seeds validadas em lote; CTest 6/6; build canônica código 0; runtime passou por `0x37992 → 0x3A530`.
- Build canônica: `python tools/ynix_query.py build limbo --generate --jobs 6` — código 0.
- CTest: 6/6 suítes aprovadas.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`; passou por `0x3A57F → 0x3A5C8` e parou em `0x25042 → 0x3E010`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
