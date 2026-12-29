# Status — Meta 453

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x379F6` e identificar o destino `0x3A900`.
- [x] Medir o preflight; o destino alcança caminho incompleto em `0x1A3898`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 452: CTest 6/6; build canônica código 0; o runtime passou por `0x379C6 → 0x3A8C0`.
- A seed `0x3A900` passou no runtime. O novo bloqueio é `Unresolved JmpReg` em `0x37992`, destino `0x3A530`; o preflight desse alvo segue incompleto após 25 instruções.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
