# Status — Meta 377

## Estado: Concluída (100%)

- [x] Confirmar que `sub_193450` e `sub_193020` podem gravar o global `0x56C028`.
- [x] Confirmar que `sub_193450` só grava o valor de `RBX`; se ele for zero, não inicializa o membro TLS.
- [x] Capturar a primeira alocação guest do Limbo: 32 bytes retornam `RAX=0`; o estado do alocador em `0x62EA18` está zerado.
- [x] Confirmar que `libc.prx` não declara inicializador (`DT_INIT=0`, `Entry Point=0`) e que `gQX+4GDQjpM` tem handler HLE `scec_malloc`.
- [x] Alterar o linker do módulo para manter exports com HLE explícito como imports HLE.
- [x] Corrigir a resolução de chamada direta a uma thunk PLT levantada, com teste regressivo.
- [x] Confirmar no código gerado a chamada a `scec_malloc`, passar CTest 6/6, regenerar e compilar a build canônica.
- [x] Executar Limbo, registrar a falha seguinte em `guest_pc=0x318c5` e abrir a Meta 378; ainda sem primeiro frame.

## Medição

- CTest raiz: 6/6 aprovados após a correção do override HLE.
- Build canônica Limbo: código 0; `Limbo.exe` atualizado em 28/12/2026 às 02:32.
- C++ gerado em `0x5CFD35`: chama `ps4::runtime::orbis::scec_malloc(ctx, mem)`.
- Execução canônica: chega a `sceVideoOutOpen` e `sceVideoOutAddFlipEvent`, mas falha em `guest_pc=0x318c5` ao ler o endereço guest inválido `0x6365786562696c8f`; ainda sem frame.
- CTest e código de build não comprovam apresentação de frame. O próximo bloqueio está na Meta 378.
- GDB: `sub_5cfd10` recebeu `RDI=0x20`; depois do caminho guest `sub_576590`, `RAX=0`.
- GDB: a região guest iniciada em `0x62EA18` contém somente zeros antes da primeira alocação.
- Build anterior e CTest: Limbo build terminou em código 0 e CTest raiz aprovou 6/6; runtime continua em `0xC00000FD`, sem frame.
- A instrumentação em `scec_malloc` não registrou falha nessa execução, confirmando que o caminho guest contorna o HLE.
- Após a alteração do linker, a execução avançou além do stack overflow até a leitura inválida em `0x318C5`. A thunk PLT levantada foi então ligada incorretamente de volta a `sub_574950`; a correção de precedência agora emite a chamada HLE direta.
