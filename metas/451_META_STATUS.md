# Status — Meta 451

## Estado: Em andamento

- [x] Confirmar o `JmpReg` em `0x37A52` e identificar o destino `0x3A880`.
- [x] Verificar que o preflight do destino decodifica 16 instruções até `0x3A8A4`.
- [ ] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [ ] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [ ] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 450: CTest 6/6; build canônica código 0; o runtime passou pelos destinos `0x3AB40` e `0x3AAE0`.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; bloqueio em `0x37A52 → 0x3A880`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
