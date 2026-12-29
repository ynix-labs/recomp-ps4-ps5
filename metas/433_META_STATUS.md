# Status — Meta 433

## Estado: Concluída (100%)

- [x] Registrar `0x2EA970` no manifesto de seeds.
- [x] Atualizar o teste de encaminhamento do manifesto.
- [x] Confirmar no ELF uma instrução no alvo `0x2EA970`.
- [x] Passar o teste direcionado das ferramentas.
- [x] Regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o estado medido no GitHub.

## Medição inicial

- O manifesto encaminhou `0x2EA970`; a build canônica foi regenerada e compilada com código 0.
- A execução passou por `0x1A6A30 → 0x2EA970` e avançou até `Unresolved CallMemDisp at 0x1A44E0`, destino `0x1BD200`, `this=0x16A42D0`, vtable `0x503090`.
- Resumo runtime: `HLE=516`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`. Ainda sem submit GNM, flip ou primeiro frame.
- A próxima meta registra `0x1BD200`.
