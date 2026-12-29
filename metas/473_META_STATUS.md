# Status — Meta 473

## Estado: Concluída (100%)

- [x] Identificar `xbxNatawohc` como `sceGnmSubmitAndFlipCommandBuffers`.
- [x] Registrar o NID PS4 e implementar submit+flip lendo os argumentos restantes na pilha.
- [x] Adicionar testes do resolver e do handler; build do recompilador passou e CTest ficou 6/6.
- [x] Build canônica concluiu com `limbo: 0`.
- [x] Runtime executou submit+flip com retorno 0 e avançou ao próximo import `yvZ73uQUqrk` em `0x511A10`.
- [x] Atualizar documentação e criar Meta 474 antes da publicação.

## Resultado medido

- O resumo runtime registra a HLE `sceGnmSubmitCommandBuffers`; a chamada combinada logou `handle=1 buffer=0 mode=1 arg=1 result=0`.
- O jogo ainda não confirmou primeiro frame; Meta 474 investigará o import `sceGnmSubmitDone`.
