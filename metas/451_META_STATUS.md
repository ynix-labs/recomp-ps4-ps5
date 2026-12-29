# Status — Meta 451

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x37A52` e identificar o destino `0x3A880`.
- [x] Verificar que o preflight do destino decodifica 16 instruções até `0x3A8A4`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 450: CTest 6/6; build canônica código 0; o runtime passou pelos destinos `0x3AB40` e `0x3AAE0`.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; bloqueio em `0x37A52 → 0x3A880`.
- A seed `0x3A880` passou no runtime. O novo bloqueio é `Unresolved JmpReg` em `0x379C6`, destino `0x3A8C0`; o preflight segue como incompleto ao alcançar `0x1A3898` (Meta 452).
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
