# Meta 22 — Status: Endereçamento de Pilha (`lea [rsp/rbp+disp]`) & Lifter

> Info: [22_META_INFO](22_META_INFO.md) | Próxima Meta: [23_META_INFO](23_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `OpKind::LeaRegBaseDisp` adicionado em [op_kind.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/enums/op_kind.hpp).
- [x] Decodificação de `0x8D` (`[rsp/rbp + disp8/disp32]`, incluindo SIB `0x24`) implementada em [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) e emissão C++20 em [cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp).
- [x] Teste validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
