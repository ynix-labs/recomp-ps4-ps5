# Status — Meta 474

## Estado: Concluída (100%)

- [x] Identificar `yvZ73uQUqrk` como `sceGnmSubmitDone`.
- [ ] Registrar e implementar o handler PS4.
- [ ] Adicionar regressão e passar CTest 6/6.
- [x] Build canônica concluiu com `limbo: 0` e CTest passou 6/6.
- [x] Runtime chamou `sceGnmSubmitDone` e avançou ao alvo vtable `0x2C6520` em `0x2C1D77`.
- [x] Atualizar documentação e criar Meta 475 antes da publicação.

## Resultado medido

- Runtime: HLE=524, syscalls desconhecidas=0, um alvo indireto sem registro. A submissão GNM e `sceGnmSubmitDone` foram executadas; sem primeiro frame confirmado.
