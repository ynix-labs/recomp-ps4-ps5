# Status — Meta 306

## Estado: Concluída (100%)

## Checklist
- [x] Registrar a falha `0xffffffffffffffe0` em `guest_pc=0x1932e3`.
- [x] Localizar o cálculo no código gerado: `FS:[0] + [0x510AE0]`.
- [x] Capturar `FS_BASE=0xd70800`, `FS:[0]=0` e `[0x510AE0]=-32`.
- [x] Capturar um `scec_memcpy` que grava em `[0xa04b60,0xf05db0)`, zerando a TLS do runtime.
- [x] Mover heap/TLS/dynamic maps do runtime acima da região usada pelo bootstrap e cobrir a configuração no teste e2e.
- [x] Adicionar os destinos virtuais observados `0x197b30`, `0x197c00` e `0x197aa0` à geração canônica.
- [x] Executar CTest: 6/6 passaram.
- [x] Executar Limbo: passou por `0x1932e3`; o erro atual é uma leitura inválida em `0x2df2ff`.
- [x] Atualizar documentação e criar a Meta 307 antes de publicar.
