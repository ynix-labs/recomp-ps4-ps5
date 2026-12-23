# Meta 18 — Status: Resolução de *Jump Tables* & Dados `.rodata` no Lifter

> Info: [18_META_INFO](18_META_INFO.md) | Próxima Meta: [19_META_INFO](19_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Tipo [jump_table_info.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/jump_table_info.hpp) criado em `include/lifter/types/` e vinculado a [lifted_function.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/lifted_function.hpp).
- [x] `X86Lifter::resolve_jump_table` implementado em [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) lendo tabelas de saltos em `.rodata`.
- [x] Despacho `switch (ctx.regs[...]) { case ...: goto loc_...; }` implementado no [cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp).
- [x] Teste de *jump table* validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
