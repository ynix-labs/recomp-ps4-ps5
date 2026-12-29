# Status — Meta 441

## Estado: Concluída (100%)

- [x] Registrar `0x1BE520` no manifesto de seeds.
- [x] Atualizar o teste de encaminhamento do manifesto.
- [x] Passar os testes direcionados e CTest.
- [x] Regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o resultado no GitHub.

## Medição inicial

- A build canônica terminou com código 0; CTest passou 6/6.
- A execução passou por `0x1A453D → 0x1BE520` e avançou até `Unresolved CallMemDisp at 0x1A4563`, destino `0x1BDD10`, `this=0x16A42D0`, vtable `0x503090`.
- Resumo runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; `sceGnmSetPsShader x2`. Nenhum submit GNM, flip ou primeiro frame foi confirmado.
- A próxima meta registra `0x1BDD10`.
