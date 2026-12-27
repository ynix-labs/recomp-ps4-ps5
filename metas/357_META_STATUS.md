# Status — Meta 357

## Estado: Concluída (100%)

## Checklist

- [x] Correlacionar guest `0x5C8416` com offset `0x54416` de `libc.prx`.
- [x] Identificar os bytes `0f ae 87 20 01 00 00` como `FXSAVE [RDI+0x120]`.
- [x] Implementar FXSAVE/FXRSTOR no lifter, emissor e estado do CPU.
- [x] Adicionar testes direcionados para a imagem FXSAVE e round-trip.
- [x] Rodar CTest (6/6), regenerar e compilar a build canônica (`limbo: 0`).
- [x] Executar Limbo e confirmar avanço além de `0x5C8416` até o próximo bloqueio em `0x5C8444`.
- [x] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica: código 0; CTest: 6/6.
- Runtime: o import TLS passou; leitura inválida em `guest_pc=0x5c8418` após o `FXSAVE` não decodificado em `0x5c8416`.
- Ainda sem primeiro frame.

## Validação final

- Build canônica: código 0; CTest: 6/6.
- C++ gerado em `0x5C8416`: `mem.fxsave(ctx, ctx.regs[7] + 288, false)`.
- Runtime passou por `FXSAVE` e seguiu até `MOV [RDI+0xE8], CS` em `0x5C8444`; esse é o bloqueio da Meta 359.
- Ainda sem primeiro frame.
