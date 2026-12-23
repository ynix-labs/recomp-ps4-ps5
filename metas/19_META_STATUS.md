# Meta 19 — Status: Chamadas `call [rip+disp32]` (GOT/PLT) & Stubs Orbis OS

> Info: [19_META_INFO](19_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar `OpKind::CallRipRelMem` em `include/lifter/enums/op_kind.hpp`.
- [ ] Decodificar `0xFF 0x15 disp32` no `X86Lifter`.
- [ ] Vincular endereços GOT/PLT de `bin.relocations` ao `NidResolver` no `CppEmitter`.
- [ ] Validar com testes no `ctest`.
