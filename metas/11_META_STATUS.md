# Meta 11 — Status: Registradores de Contexto GPU (PM4) & Memória Gráfica

> Info: [11_META_INFO](11_META_INFO.md) | Próxima Meta: [12_META_INFO](12_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Tipo [gpu_context_state.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/types/gpu_context_state.hpp) criado no padrão `include/runtime/types/`.
- [x] Pacotes `PM4_IT_SET_CONTEXT_REG` aplicados diretamente no `GpuContextState` dentro do `VideoOutDevice` ([gpu_backend.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/gpu_backend.cpp)).
- [x] Stubs `sceKernelAllocateDirectMemory` e `sceKernelMapDirectMemory` implementados em [orbis_hle.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/orbis_hle.cpp) e registrados no `NidResolver` ([nid_resolver.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/loader/nid_resolver.cpp)).
- [x] Suíte `runtime_av_tests` validada (**5/5 testes passando** no `ctest`).
