# Status — Meta 403

## Estado: Em andamento

- [x] Capturar o destino vtable `0x1A8590` na chamada em `0x1A64C5`.
- [x] Executar preflight no destino e registrar a instrução incompleta em `0x1A8793`.
- [ ] Validar a slot da vtable `0x501D60` e o limite real do bloco.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento, se válido.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1A8590`: 174 instruções decodificadas; instrução incompleta em `0x1A8793`.
- Runtime anterior: `Unresolved CallMemDisp` em `0x1A64C5`, destino `0x1A8590`.
- Ainda sem submit GNM, flip ou primeiro frame.
