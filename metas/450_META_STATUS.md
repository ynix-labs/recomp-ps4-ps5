# Status — Meta 450

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x37A24` e identificar o destino `0x3AAE0`.
- [x] Verificar que o preflight do destino decodifica 24 instruções até `0x3AB0C`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 449: CTest 6/6; build canônica código 0; o runtime passou pelo destino `0x3AB40`.
- A seed `0x3AAE0` passou no runtime. O novo bloqueio é `Unresolved JmpReg` em `0x37A52`, destino `0x3A880`; o preflight decodifica 16 instruções até `0x3A8A4` (Meta 451).
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
