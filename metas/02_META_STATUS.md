# Meta 02 — Status: Lifter x86-64, CFG Multi-Função & Emissor C++20

> Info: [02_META_INFO](02_META_INFO.md) | Próxima Meta: [03_META_INFO](03_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `X86Lifter::lift_program` descobrindo múltiplas funções e nomeando via tabela de símbolos ou `sub_<hex>`.
- [x] Decodificação de `lea [rip+disp32]`, `mov [reg+disp]`, `mov reg, [reg+disp]`, `test` e saltos curtos/longos.
- [x] `MemorySpace::read64` e `MemorySpace::write64` adicionados ao `runtime`.
- [x] `CppEmitter::emit_project` gerando `recompiled_main.cpp` e `CMakeLists.txt` vinculados ao `runtime`.
- [x] Comando `ps4recomp --pkg-recomp` integrado na CLI.
- [x] Teste multi-função validado em `recomp_tests`.
