# Runtime Orbis OS HLE

`MemorySpace` oferece operações atômicas para compare-and-exchange escalar e de 128 bits. O `LOCK CMPXCHG16B` compara os pares `RDX:RAX` e grava `RCX:RBX` quando iguais. Em caso de falha, carrega a dupla observada de volta em `RDX:RAX` e atualiza `ZF`.

> Índice: [Documentação](README.md) | Anterior: [Lifter & Emissor](LIFTER_AND_EMITTER.md)

O módulo `runtime` (`ps4::runtime`) fornece o ambiente de execução nativo para o código C++20 gerado pelo recompilador.

## Componentes Principais
* **`CpuContext`**: Mantém os 16 registradores de propósito geral x86-64 (`rax`..`r15`), os 16 registradores SIMD de 128 bits (`xmm[0..15]`), `rip` e flags (`zf`, `sf`, `cf`), seguindo os índices padrão da System V AMD64 ABI (`RDI`, `RSI`, `RDX`, `RCX`, `R8`, `R9` para argumentos e `RAX` para retorno).
* **`MemorySpace`**: Espaço de endereçamento virtual mapeado com operações seguras `read_bytes`, `write_bytes`, `read64`, `write64`, `push64` e `pop64`.
* **`SyncManager` ([sync_manager.hpp](../include/runtime/sync_manager.hpp))**: Gerencia *threads* reais (`std::thread` via `scePthreadCreate` com despacho de função por endereço virtual, `scePthreadJoin`, `scePthreadSelf`), mutexes (`scePthreadMutex*`) e semáforos (`sceKernel*Sema`).
* **`ModuleManager` ([module_manager.hpp](../include/runtime/module_manager.hpp))**: Gerencia módulos dinâmicos `.prx`/`.sprx` carregados (`sceKernelLoadStartModule`, `sceKernelStopUnloadModule`) e resolução de símbolos (`sceKernelDlsym`).
* **`RuntimeLogger` ([logger.hpp](../include/runtime/logger.hpp))**: Sistema estruturado de logs (`Trace`, `Info`, `Warn`, `Error`) e telemetria (`RuntimeTelemetry`) contabilizando chamadas HLE e *syscalls* não implementadas.
* **Stubs Orbis OS (`ps4::runtime::orbis`)**:
  * `libkernel`: `sceKernelUsleep`, `sceKernelGetProcessTime`, `sceKernelClockGettime`, `sceKernelGettimeofday`, `sceKernelOpen`, `sceKernelRead`, `sceKernelWrite`, `sceKernelLseek`, `sceKernelClose`, `sceKernelStat`, `sceKernelFstat`, `sceKernelAllocateDirectMemory`, `sceKernelMapDirectMemory`, `scePthreadMutex*`, `sceKernel*Sema`, `orbis_syscall` (despacho `sys_read`, `sys_write`, `sys_open`, `sys_close`, `sys_stat`, `sys_fstat`, `sys_clock_gettime`, `sys_lseek`)
  * `libSceSysmodule`: `sceSysmoduleLoadModule`
  * `libSceUserService`: `sceUserServiceInitialize`, `sceUserServiceGetInitialUser`
  * `libSceSaveData`: `sceSaveDataInitialize`, `sceSaveDataMount`, `sceSaveDataUmount`, `sceSaveDataDelete` (ponto de montagem `/savedata0`)
  * `libSceNet`: `sceNetInit`
  * `libSceVideoOut`: `sceVideoOutOpen`, `sceVideoOutRegisterBuffers`, `sceVideoOutSubmitFlip` (via `VideoOutDevice` com janela Win32 opcional)
  * `libScePad`: `scePadInit`, `scePadOpen`, `scePadReadState` (via `PadDevice` com teclado Win32 opcional)
  * `libSceAudioOut`: `sceAudioOutOpen`, `sceAudioOutOutput`, `sceAudioOutClose` (via `AudioOutDevice`)
  * `libSceGnmDriver`: `sceGnmSubmitCommandBuffers`
  * `libc`: `puts`, `strlen`, `malloc`, `free`, `calloc`, `realloc`, `memcpy`, `memset`, `memcmp`, `strcmp` (via `HeapAllocator` e `MemorySpace`)

## Resolução de NIDs (`ps4::loader::NidResolver`)
Os binários do PS4 importam funções usando **NIDs** (*Name IDs* em Base64/hash, frequentemente no formato `<NID>#<Module>#<Library>`). O `NidResolver` traduz esses identificadores diretamente para os stubs de `ps4::runtime::orbis`.

---
Relacionado: [Meta 03 Info](../metas/03_META_INFO.md) • [Meta 04 Info](../metas/04_META_INFO.md)
