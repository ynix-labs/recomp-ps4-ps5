# Status — Meta 456

## Estado: Em andamento

- [x] Confirmar o `JmpReg` em `0x3A57F` e identificar o destino `0x3A5C8`.
- [x] Verificar que o preflight decodifica 15 instruções até `0x3A790`.
- [ ] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [ ] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [ ] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 455: 51 seeds validadas em lote; CTest 6/6; build canônica código 0; runtime passou por `0x37992 → 0x3A530`.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; bloqueio em `0x3A57F → 0x3A5C8`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
