# Meta 25 — Status: Semântica de 32 bits (*Zero-Extension*) & Flags `CF` no Lifter

> Info: [25_META_INFO](25_META_INFO.md) | Próxima Meta: [26_META_INFO](26_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Campo `is_64bit` adicionado em [decoded_insn.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/decoded_insn.hpp) e propagado no `X86Lifter` ([x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp)).
- [x] `JbRel`, `JaeRel`, `JbeRel` e `JaRel` adicionados em [op_kind.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/enums/op_kind.hpp) com atualização de `ctx.cf` e *zero-extension* 32-bit no [cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp).
- [x] Teste de 32-bit e `ctx.cf` validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
