# Status — Meta 406

## Estado: Em andamento

- [x] Capturar o destino guest `0x1BB7BD` no salto em `0x1BB63E`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1BB7BD`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1BB7BD`: 25 instruções decodificadas, até `0x1BB805`.
- Runtime anterior: `Unresolved JmpReg` em `0x1BB63E`, destino `0x1BB7BD`.
- Ainda sem submit GNM, flip ou primeiro frame.
