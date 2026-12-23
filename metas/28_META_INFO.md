# Meta 28 — Info: Alocador de Heap (`malloc`, `free`, `calloc`, `realloc`) na `MemorySpace`

> Índice: [Metas](README.md) | Status: [28_META_STATUS](28_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Implementar um alocador de *heap* virtual dentro da `MemorySpace` e expor os stubs `libc` (`malloc`, `free`, `calloc`, `realloc`) no `orbis_hle` e `NidResolver`, permitindo que jogos recompilados aloquem e liberem memória dinâmica dentro do espaço virtual do PS4.

## Escopo Planejado
- Métodos `alloc(size, align)` e `free(vaddr)` (ou classe `HeapAllocator`) integrados à `MemorySpace`.
- Stubs `scec_malloc`, `scec_free`, `scec_calloc`, `scec_realloc` no `orbis_hle` + NIDs no `NidResolver`.
- Testes automatizados no `runtime_av_tests`.
