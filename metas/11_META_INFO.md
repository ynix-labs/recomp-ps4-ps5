# Meta 11 — Info: Registradores de Contexto GPU (PM4) & Memória Gráfica

> Índice: [Metas](README.md) | Status: [11_META_STATUS](11_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Expandir o `VideoOutDevice` e o `Pm4Parser` no módulo `runtime` para manter um estado real dos registradores de contexto da GPU do PS4 (`SET_CONTEXT_REG`), rastrear endereços de *render targets* / *shaders* submetidos e adicionar stubs de memória direta (`sceKernelAllocateDirectMemory`, `sceKernelMapDirectMemory`).

## Escopo Planejado
- Tipo `GpuContextState` em `include/runtime/types/gpu_context_state.hpp` seguindo o padrão `types/`.
- Aplicação de pacotes `PM4_IT_SET_CONTEXT_REG` no `GpuContextState` dentro do `VideoOutDevice`.
- Stubs HLE de memória direta (`sceKernelAllocateDirectMemory`, `sceKernelMapDirectMemory`) e NIDs no `NidResolver`.
- Testes automatizados no `runtime_av_tests` validando estado de registradores GPU e alocação de memória direta.
