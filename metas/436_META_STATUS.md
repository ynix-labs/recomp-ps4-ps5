# Status — Meta 436

## Estado: Concluída (100%)

- [x] Registrar `0x1BDBD0` no manifesto de seeds.
- [x] Atualizar o teste de encaminhamento do manifesto.
- [x] Passar os testes direcionados e CTest.
- [x] Regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o resultado no GitHub.

## Medição inicial

- A build canônica terminou com código 0; CTest passou 6/6.
- A execução passou por `0x1BD695 → 0x1BDBD0` e avançou até `Unresolved CallMemDisp at 0x1A44F0`, destino `0x1BC960`, `this=0x16A42D0`, vtable `0x503090`.
- Resumo runtime: `HLE=516`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`. Nenhum submit GNM, flip ou primeiro frame foi confirmado.
- A próxima meta registra `0x1BC960`.
