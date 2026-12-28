# Status — Meta 424

## Estado: Em andamento

- [x] Capturar o destino vtable `0x37A1F0` na chamada em `0x2166FB`.
- [x] Confirmar `this=0x2E7900` e vtable `0x2642590`.
- [x] Executar preflight de `0x37A1F0` no ELF real e registrar as instruções desconhecidas.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 423 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x21920D` e parou em `Unresolved CallMemDisp` em `0x2166FB`, destino `0x37A1F0`.
- Preflight do destino encontra 19 instruções desconhecidas a partir de `0x37A24C`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
