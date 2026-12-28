# Status — Meta 407

## Estado: Em andamento

- [x] Capturar o destino `0x1B919E` em `0x1B919C`.
- [x] Executar preflight e localizar a jump table em `0x1B93A4`.
- [ ] Confirmar o significado da entrada de índice zero da tabela.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e repetir a execução do runtime.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1B919E`: código decodificado até `0x1B93A4`; tabela subsequente reportada como instruções desconhecidas.
- Runtime anterior: `Unresolved JmpReg` em `0x1B919C`, destino `0x1B919E`.
- Ainda sem submit GNM, flip ou primeiro frame.
