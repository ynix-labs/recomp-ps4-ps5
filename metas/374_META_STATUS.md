# Status — Meta 374

## Estado: Concluída (100%)

- [x] Meta criada a partir da leitura inválida observada no runtime.
- [x] Identificado `SETZ` em memória sem suporte no decoder (`0x0F 0x94` em `0x5D614A`); o decode desalinhado leva à leitura inválida em `0x5D614C`.
- [x] Decodificar e emitir `SETcc` para memória, incluindo RIP-relative, com testes regressivos.
- [x] CTest passou 6/6 e build canônica terminou com código 0.
- [x] Runtime não repetiu a leitura inválida em `0x5D614C`; avançou até nova falha de escrita em `sub_199180`. Meta 375 aberta.

## Medição inicial

- Build canônica Limbo: código 0.
- CTest: 6/6 aprovados.
- Runtime: passou pela forma `SETcc` corrigida, fez duas chamadas debug e encerrou com código `0xC00000FD`. O GDB rastreou uma exceção de memória durante `write_bytes` em `sub_199180`.
- Ainda sem primeiro frame.
