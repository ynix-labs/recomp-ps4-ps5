# Meta 24 — Status: Despacho Dinâmico em `call reg` via Tabela de Funções

> Info: [24_META_INFO](24_META_INFO.md) | Próxima Meta: [25_META_INFO](25_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `CppEmitter` ([cpp_emitter.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/emitter/cpp_emitter.cpp)) emitindo despacho via `SyncManager::instance().find_function(ctx.regs[dst_reg])` para `OpKind::CallReg`.
- [x] Aviso automático no `RuntimeLogger` para alvos indiretos não registrados.
- [x] Teste de `call rax` validado em `recomp_tests` (**5/5 testes passando** no `ctest`).
