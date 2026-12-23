# Meta 28 — Status: Alocador de Heap (`malloc`, `free`, `calloc`, `realloc`)

> Info: [28_META_INFO](28_META_INFO.md) | Próxima Meta: [29_META_INFO](29_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `HeapAllocator` implementado em [heap_allocator.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/runtime/heap_allocator.hpp) e [heap_allocator.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/heap_allocator.cpp) com reutilização *first-fit* de blocos livres e alinhamento de 16 bytes.
- [x] Stubs `scec_malloc`, `scec_free`, `scec_calloc` e `scec_realloc` adicionados em [orbis_hle.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/orbis_hle.cpp) e registrados em [nid_resolver.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/loader/nid_resolver.cpp).
- [x] Testes de alocação, preservação no `realloc`, liberação e reutilização zerada no `calloc` validados em `runtime_av_tests` (**5/5 testes passando** no `ctest`).
