# Meta 13 — Info: Primitivas de Threading & Sincronização Orbis OS

> Índice: [Metas](README.md) | Status: [13_META_STATUS](13_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Implementar no `orbis_runtime` e no `NidResolver` as primitivas básicas de *threading* e sincronização do Orbis OS (`scePthreadMutexInit`, `scePthreadMutexLock`, `scePthreadMutexUnlock`, `scePthreadMutexDestroy`, `sceKernelCreateSema`, `sceKernelWaitSema`, `sceKernelSignalSema`), todas documentadas em PT-BR.

## Escopo Planejado
- Gerenciador de mutexes e semáforos em `include/runtime/` utilizando `std::mutex` e `std::condition_variable`.
- Stubs HLE no `orbis_hle` e registro dos NIDs no `NidResolver`.
- Testes automatizados no `runtime_av_tests` validando criação, travamento, sinalização e destruição.
