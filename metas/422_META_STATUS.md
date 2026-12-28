# Status — Meta 422

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1BA6B0` na chamada em `0x3D0EE`.
- [x] Confirmar `this=0x172E240` e vtable `0x502DF0`.
- [x] Executar preflight de `0x1BA6B0` no ELF real (156 instruções até `0x1BA89B`).
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest (6/6) e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 421 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x29D95` e parou em `Unresolved CallMemDisp` em `0x3D0EE`, destino `0x1BA6B0`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- A seed `0x1BA6B0` foi adicionada ao manifesto cumulativo e ao teste da ferramenta.
- Build canônica concluída com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x3D0EE` e parou em `Unresolved JmpReg` em `0x21920D`, destino `0x219289`.
- Preflight de `0x219289` identifica 20 instruções desconhecidas a partir de `0x2192F1`, bytes `FF FF FF 69 FF FF FF 99`. VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
