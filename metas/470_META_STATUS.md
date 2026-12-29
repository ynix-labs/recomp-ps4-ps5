# Status — Meta 470

## Estado: Concluída (100%)

- [x] Identificar `jg33rEKLfVs` como `sceGnmIsUserPaEnabled`.
- [x] Registrar e implementar a resposta HLE false no perfil PS4.
- [x] Resolver o handler em thunk PLT de salto RIP e adicionar regressão.
- [x] CTest passou 6/6; build limpa canônica terminou com código 0.
- [x] Runtime passou pela importação e avançou para uma falha de chamada indireta em outra thread.
- [x] Atualizar documentação e criar a Meta 471 antes da publicação.

## Resultado medido

- `sceGnmIsUserPaEnabled` foi resolvida e o handler false foi emitido para o salto thunk.
- Novo erro: thread `0x195820` falha em `Unresolved CallMemDisp at 0x195A54`; destino indireto observado `0x312E6F73`, `this=0`, vtable `0x1E55FD0` e variantes de mesma alocação. Sem primeiro frame.
