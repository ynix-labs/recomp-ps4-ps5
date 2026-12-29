# Status — Meta 424

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x37A1F0` na chamada em `0x2166FB`.
- [x] Confirmar `this=0x2E7900` e vtable `0x2642590`.
- [x] Executar preflight de `0x37A1F0` no ELF real e registrar as instruções desconhecidas.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest (6/6).
- [x] Executar Limbo com o executável regenerado e registrar o próximo bloqueio.
- [x] Atualizar a documentação e publicar o estado atual no GitHub.

## Medição inicial

- Build da Meta 423 terminou com código 0; CTest passou 6/6.
- Runtime ultrapassou `0x21920D` e parou em `Unresolved CallMemDisp` em `0x2166FB`, destino `0x37A1F0`.
- Preflight do destino encontra 19 instruções desconhecidas a partir de `0x37A24C`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Tentativa de validação

- A seed `0x37A1F0` e o teste de encaminhamento estão no worktree.
- A compilação de 223 partes C++ terminou; o linker não conseguiu substituir `Limbo.exe` porque o executável estava aberto (`Permission denied`). O processo `Limbo.exe` (PID 172, iniciado pelo Explorer) continua ativo.
- A execução instrumentada do executável anterior repetiu o bloqueio em `0x2166FB → 0x37A1F0`; não valida a nova seed.
- A primeira rodada de CTest foi interrompida durante a compilação do projeto temporário E2E. Na rodada completa seguinte, com `PATH` restrito às ferramentas necessárias, as seis suítes passaram em 257,63 s.

## Validação final

- Depois de encerrar a instância antiga, a build canônica foi regenerada e compilada com sucesso: `games/build/standalone/Limbo/build/Limbo.exe` (438.755.123 bytes).
- CTest passou 6/6 em 188,00 s. O runtime regenerado ultrapassou `0x2166FB → 0x37A1F0` e chegou ao bloqueio seguinte em `0x29DB1 → 0x2F45D0`.
- O preflight de `0x2F45D0` identificou 12 instruções incompletas, com primeiro ponto em `0x38AF90`. Sem submit GNM, flip ou primeiro frame confirmado.
