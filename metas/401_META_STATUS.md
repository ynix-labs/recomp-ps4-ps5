# Status — Meta 401

## Estado: Em andamento

- [x] Capturar o destino vtable `0x1B9BF0` na chamada em `0x1B92D0`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B9BF0`.
- [ ] Validar a slot da vtable `0x502D80`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B9BF0`: 134 instruções decodificadas, até `0x1B9DA5`.
- Runtime anterior: `Unresolved CallMemDisp` em `0x1B92D0`, destino `0x1B9BF0`.
- Ainda sem submit GNM, flip ou primeiro frame.
