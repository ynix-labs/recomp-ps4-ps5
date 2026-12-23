# Meta 10 — Status: Decodificação x86-64 Avançada (`imul`, Shifts, Bitwise & SIB)

> Info: [10_META_INFO](10_META_INFO.md) | Próxima Meta: [11_META_INFO](11_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Novos `OpKind` adicionados em [op_kind.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/types/op_kind.hpp) (`ImulRegReg`, `ImulRegRegImm`, `AndRegReg`, `AndRegImm32`, `OrRegReg`, `OrRegImm32`, `ShlRegImm`, `ShrRegImm`, `SarRegImm`).
- [x] Decodificação implementada no `X86Lifter` ([x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp)) e emissão C++20 correspondente no `CppEmitter` ([cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp)).
- [x] Testes unitários validados no `recomp_tests` (**5/5 testes passando** no `ctest`).
