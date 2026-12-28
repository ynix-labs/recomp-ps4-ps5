# Status — Meta 405

## Estado: Em andamento

- [x] Capturar o destino vtable `0x1A8BE0` na chamada em `0x1A8663`.
- [x] Executar preflight no destino e registrar a instrução incompleta em `0x1A8CA8`.
- [ ] Validar a slot da vtable `0x501D60` e o limite real do bloco.
- [ ] Adicionar a seed cumulativa e atualizar o teste de encaminhamento, se válido.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo bloqueio e eventos gráficos.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Preflight em `0x1A8BE0`: 66 instruções decodificadas; instrução incompleta em `0x1A8CA8`.
- Runtime anterior: `Unresolved CallMemDisp` em `0x1A8663`, destino `0x1A8BE0`.
- Ainda sem submit GNM, flip ou primeiro frame.
