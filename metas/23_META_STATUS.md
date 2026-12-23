# Meta 23 — Status: Despacho de Funções por Endereço em `scePthreadCreate`

> Info: [23_META_INFO](23_META_INFO.md) | Próxima Meta: [24_META_INFO](24_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `SyncManager::register_function` e `SyncManager::find_function` adicionados em [sync_manager.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/sync_manager.hpp) e [sync_manager.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/sync_manager.cpp).
- [x] `scePthreadCreate` em [orbis_hle.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/orbis_hle.cpp) executando funções recompiladas reais em `std::thread` com `CpuContext` e pilha isolada.
- [x] `CppEmitter` ([cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp)) emitindo `register_recompiled_functions()` no `main()` gerado.
- [x] Teste de *thread* com função real validado em `runtime_av_tests` (**5/5 testes passando** no `ctest`).
