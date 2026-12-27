# Status — Meta 369

## Estado: Concluída (100%)

## Checklist

- [x] Confirmar o alvo guest `0x5857E0` e adicioná-lo ao manifesto cumulativo de seeds do Limbo.
- [x] CTest passou 6/6 e a build canônica terminou com código 0.
- [x] Runtime passou por `0x58CA7E` e identificou o próximo alvo indireto.
- [x] Atualizar documentação e abrir a Meta 370 antes da publicação.

## Medição inicial

- Meta 368: CTest passou 6/6; build canônica terminou com código 0.
- Runtime passou pelo import `msync` e parou em `CallMemDisp` na origem `0x58CA7E`, destino guest `0x5857E0`.
- A geração incluiu e registrou `0x5857E0`; runtime passou pela chamada e parou em `CallReg` na origem `0x5C7902`, destino guest `0x5BEAD0`.
- Ainda sem primeiro frame.
