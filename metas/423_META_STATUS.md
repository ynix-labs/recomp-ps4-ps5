# Status — Meta 423

## Estado: Concluída (100%)

- [x] Capturar o destino indireto `0x219289` no salto em `0x21920D`.
- [x] Executar preflight no ELF real e identificar o estado de decodificação.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Passar CTest (6/6) e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 422 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x3D0EE` e parou em `Unresolved JmpReg` em `0x21920D`, destino `0x219289`.
- Preflight do destino identifica 20 instruções desconhecidas a partir de `0x2192F1`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- A seed `0x219289` foi adicionada ao manifesto cumulativo e ao teste da ferramenta.
- Build canônica concluída com código 0; CTest passou 6/6.
- Runtime ultrapassou o salto em `0x21920D` e parou em `Unresolved CallMemDisp` em `0x2166FB`, destino `0x37A1F0`, `this=0x2E7900`, vtable `0x2642590`.
- Preflight de `0x37A1F0` identifica 19 instruções desconhecidas a partir de `0x37A24C`, começando com bytes `C5 C1 6A C6 C5 F9 7F 47`. VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
