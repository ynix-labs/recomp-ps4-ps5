# Status — Meta 358

## Estado: Concluída (100%)

## Checklist

- [x] Localizar o próximo bloqueio em `guest_pc=0x5C8433` após `FXSAVE`.
- [x] Confirmar bytes `9C 8F 87 F0 00 00 00` em `libc.prx` como `PUSHFQ; POP [RDI+0xF0]`.
- [x] Implementar decodificação e emissão de `PUSHFQ`.
- [x] Adicionar teste unitário direcionado aos bits empilhados e ao decode.
- [x] Rodar CTest (6/6), build canônica (`limbo: 0`) e runtime do Limbo.
- [x] Confirmar execução de `PUSHFQ` em `0x5C8433`; runtime avançou até a instrução desconhecida seguinte em `0x5C8444`.
- [x] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica após Meta 357: código 0.
- CTest: 6/6 aprovados.
- Runtime CLI com a nova build: passa por `PUSHFQ` em `0x5C8433`; o erro seguinte aponta para bytes `8C 8F E8 00 00 00`, uma instrução `MOV [RDI+0xE8], CS` não implementada.
- Ainda sem primeiro frame.

## Validação final

- CTest: 6/6 aprovados; build canônica do Limbo: código 0.
- C++ gerado empilha `ctx.rflags()` com `mem.push64` em `0x5C8433` e mantém o `POP [RDI+0xF0]` em `0x5C8434` alinhado.
- Runtime avançou até `MOV [RDI+0xE8], CS` em `0x5C8444` (Meta 359). Ainda sem primeiro frame.
