# Meta 13 — Status: Primitivas de Threading & Sincronização Orbis OS

> Info: [13_META_INFO](13_META_INFO.md) | Próxima Meta: [14_META_INFO](14_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `SyncManager` implementado em [sync_manager.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/sync_manager.hpp) e [sync_manager.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/sync_manager.cpp) com mutexes e semáforos (`std::mutex` + `std::condition_variable`).
- [x] Stubs `scePthreadMutexInit`, `scePthreadMutexLock`, `scePthreadMutexUnlock`, `scePthreadMutexDestroy`, `sceKernelCreateSema`, `sceKernelWaitSema`, `sceKernelSignalSema` e `sceKernelDeleteSema` adicionados ao `orbis_hle` e registrados no `NidResolver`.
- [x] Suíte `runtime_av_tests` validando sincronização (**5/5 testes passando** no `ctest`).
