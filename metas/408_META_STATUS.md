# Status — Meta 408

## Estado: Em andamento

- [x] Capturar o destino vtable `0x3ADF0` na chamada em `0x395B5`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x3ADF0`.
- [ ] Validar a slot da vtable `0x4F0B40`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x3ADF0`: 69 instruções decodificadas, até `0x3AEE8`.
- Runtime anterior: `Unresolved CallMemDisp` em `0x395B5`, destino `0x3ADF0`.
- Ainda sem submit GNM, flip ou primeiro frame.
