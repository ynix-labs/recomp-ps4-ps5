# Meta 11 — Status: Registradores de Contexto GPU (PM4) & Memória Gráfica

> Info: [11_META_INFO](11_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Criar `include/runtime/types/gpu_context_state.hpp`.
- [ ] Aplicar `PM4_IT_SET_CONTEXT_REG` no `VideoOutDevice`.
- [ ] Implementar `sceKernelAllocateDirectMemory` e `sceKernelMapDirectMemory` no `orbis_hle` + `NidResolver`.
- [ ] Validar no `runtime_av_tests` e `ctest`.
