# Status — Meta 409

## Estado: Em andamento

- [x] Capturar o destino vtable `0x48CC0` na chamada em `0x46DF8`.
- [x] Executar preflight no endereço guest `0x48CC0`.
- [ ] Validar a slot da vtable `0x4F1710`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x48CC0`: uma instrução decodificada.
- Runtime anterior: `Unresolved CallMemDisp` em `0x46DF8`, destino `0x48CC0`.
- Ainda sem submit GNM, flip ou primeiro frame.
