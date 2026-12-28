# Status — Meta 398

## Estado: Em andamento

- [x] Capturar o destino `0x3B980` na chamada indireta em `0x68471`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x3B980`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x3B980`: 166 instruções decodificadas, até `0x3BC1D`.
- O runtime anterior avançou além da vtable `0x1B9580`, mas parou em `0x68471`.
- Ainda sem submit GNM, flip ou primeiro frame.
