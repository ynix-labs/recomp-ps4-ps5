# Meta 17 — Status: Tabela de Saltos (*Jump Tables*) & Blocos Básicos no Lifter

> Info: [17_META_INFO](17_META_INFO.md) | Próxima Meta: [18_META_INFO](18_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Tipo [basic_block.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/basic_block.hpp) criado em `include/lifter/types/` documentado em PT-BR.
- [x] `X86Lifter::recover_basic_blocks` e `lift_function` atualizados em [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) com busca BFS intra-função preservando múltiplos retornos e blocos após `ret` antecipado.
- [x] Documentação atualizada em [LIFTER_AND_EMITTER.md](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/docs/LIFTER_AND_EMITTER.md), [GPU_AND_SHADERS.md](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/docs/GPU_AND_SHADERS.md), [ORBIS_RUNTIME.md](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/docs/ORBIS_RUNTIME.md) e [PACKAGING_AND_VFS.md](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/docs/PACKAGING_AND_VFS.md).
- [x] Testes de múltiplos blocos básicos e múltiplos `ret` validados em `recomp_tests`.
