# Meta 19 — Status: Chamadas `call [rip+disp32]` (GOT/PLT) & Stubs Orbis OS

> Info: [19_META_INFO](19_META_INFO.md) | Próxima Meta: [20_META_INFO](20_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `OpKind::CallRipRelMem` adicionado em [op_kind.hpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/include/lifter/enums/op_kind.hpp).
- [x] Decodificação de `0xFF 0x15 disp32` implementada no [x86_lifter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/lifter/x86_lifter.cpp) calculando `target_addr = rip + 6 + disp32`.
- [x] `CppEmitter` ([cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp)) conectando `bin.relocations` (`R_X86_64_JUMP_SLOT` / `R_X86_64_GLOB_DAT`) via `NidResolver` diretamente aos stubs de `ps4::runtime::orbis`.
- [x] Teste GOT/PLT validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
