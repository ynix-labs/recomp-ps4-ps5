# Meta 26 — Status: Suporte a `movzx` / `movsx` & Extensões de Sinal/Zero

> Info: [26_META_INFO](26_META_INFO.md) | Próxima Meta: [27_META_INFO](27_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `MovzxRegReg` e `MovsxRegReg` adicionados em [op_kind.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/enums/op_kind.hpp).
- [x] Decodificação de `movzx` (`0x0F 0xB6/0xB7`), `movsx` (`0x0F 0xBE/0xBF`) e `movsxd` (`0x63`) implementada em [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) e emissão C++20 em [cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp).
- [x] Testes de extensão de zero e sinal validados em `recomp_tests` (**5/5 testes passando** no `ctest`).
