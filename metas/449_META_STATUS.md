# Status — Meta 449

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x37902` e identificar o destino `0x3AB40`.
- [x] Verificar que o preflight do destino decodifica 16 instruções até `0x3AB64`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 448: CTest 6/6; build canônica código 0; `VROUNDSS` não aparece mais como desconhecido em `0x223B1B`.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; bloqueio em `0x37902 → 0x3AB40`.
- A seed `0x3AB40` passou no runtime. O novo bloqueio é `Unresolved JmpReg` em `0x37A24`, destino `0x3AAE0`; o preflight decodifica 24 instruções até `0x3AB0C` (Meta 450).
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
