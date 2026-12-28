# Status — Meta 403

## Estado: Concluída (100%)

- [x] Capturar o destino vtable `0x1A8590` na chamada em `0x1A64C5`.
- [x] Executar preflight no destino e registrar a instrução incompleta em `0x1A8793`.
- [x] Validar o destino guest `0x1A8590` no ELF.
- [x] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [x] Regenerar e compilar a build canônica do Limbo.
- [x] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1A8590`: 174 instruções decodificadas; instrução incompleta em `0x1A8793`.
- CTest: 6/6 passaram; build canônica concluída com código 0.
- Runtime: passou pela chamada em `0x1A64C5` e avançou até `Unresolved CallMemDisp` em `0x1A85FB`, destino `0x1B93E0`, com `this=0x171DB50` e vtable `0x502D10`.
- A instrução incompleta de `0x1A8793` não foi alcançada nesta execução. Ainda sem submit GNM, flip ou primeiro frame.
