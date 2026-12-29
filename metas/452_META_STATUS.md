# Status — Meta 452

## Estado: Concluída (100%)

- [x] Confirmar o `JmpReg` em `0x379C6` e identificar o destino `0x3A8C0`.
- [x] Medir o preflight: ele segue até um caminho incompleto em `0x1A3898`.
- [x] Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento.
- [x] Rodar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar documentação e publicar no GitHub.

## Medição inicial

- Meta 451: CTest 6/6; build canônica código 0; o runtime passou por `0x37A52 → 0x3A880`.
- Runtime: `HLE=517`, `syscalls desconhecidas=0`, `alvos indiretos sem registro=1`; bloqueio em `0x379C6 → 0x3A8C0`.
- A seed `0x3A8C0` foi gerada e executada; o caminho passou pelo endereço e chegou ao próximo dispatch, `0x379F6 → 0x3A900` (Meta 453).
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
