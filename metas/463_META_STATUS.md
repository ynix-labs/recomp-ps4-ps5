# Status — Meta 463

## Estado: Concluída (100%)

- [x] Medir a leitura inválida em `guest_pc=0x21EA45` e capturar o contexto guest.
- [x] Confirmar os bytes `66 A9 C0 01 0F 85 82 01 00 00` em `0x21EA3C`.
- [x] Implementar `TEST AX, imm16` com prefixo `66` e preservar `TEST EAX/RAX, imm32`.
- [x] Adicionar teste que verifica comprimento 4, alinhamento do `JNE` em `0x21EA40` e destino `0x21EBC8`.
- [x] CTest passou 6/6; tools passou 14/14.
- [x] Relinkar `ps4recomp`, passar pelo preflight e regenerar/compilar a build canônica com código 0.
- [x] Executar o runtime e confirmar avanço além de `0x21EA45`.
- [x] Atualizar documentação e criar a Meta 464 antes de publicar.

## Resultado medido

- O decoder agora emite `TEST AX, imm16` em `0x21EA3C` e `JNE` em `0x21EA40`; o deslocamento `0x82` não é tratado como opcode.
- O runtime avançou além da falsa leitura inválida e agora para em `guest_pc=0x2E3225`: chamada vtable sem destino registrado, alvo `0x2E3670`, vtable `0x50ED30`, slot `+0x18`.
- O runtime reportou HLE=500, syscalls desconhecidas=0 e um alvo indireto não resolvido. Ainda sem submit GNM, flip ou primeiro frame.
