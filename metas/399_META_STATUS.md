# Status — Meta 399

## Estado: Em andamento

- [x] Capturar o destino guest `0x1B7980` na chamada em `0x3B919`.
- [x] Confirmar que o preflight do ELF decodifica código a partir de `0x1B7980`.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B7980`: 48 instruções decodificadas, até `0x1B7A0A`.
- Runtime anterior: `Unresolved CallReg` em `0x3B919`, destino `0x1B7980`.
- HLE=510; syscalls desconhecidas=0; ainda sem submit GNM, flip ou primeiro frame.
