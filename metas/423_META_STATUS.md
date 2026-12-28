# Status — Meta 423

## Estado: Em andamento

- [x] Capturar o destino indireto `0x219289` no salto em `0x21920D`.
- [x] Executar preflight no ELF real e identificar o estado de decodificação.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 422 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x3D0EE` e parou em `Unresolved JmpReg` em `0x21920D`, destino `0x219289`.
- Preflight do destino identifica 20 instruções desconhecidas a partir de `0x2192F1`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
