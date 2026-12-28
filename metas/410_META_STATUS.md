# Status — Meta 410

## Estado: Em andamento

- [x] Capturar o destino vtable `0x18AEF0` na chamada em `0x196A82`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x18AEF0`.
- [ ] Validar a slot da vtable `0x500660`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x18AEF0`: 40 instruções decodificadas, até `0x18AF35`.
- Runtime anterior: `Unresolved CallMemDisp` em `0x196A82`, destino `0x18AEF0`.
- `sceSystemServiceParamGetInt` executado; ainda sem submit GNM, flip ou primeiro frame.
