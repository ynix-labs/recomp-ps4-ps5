# Meta 22 — Status: Endereçamento de Pilha (`lea [rsp/rbp+disp]`) & Próximos Passos do Lifter

> Info: [22_META_INFO](22_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar `OpKind::LeaRegBaseDisp` em `include/lifter/enums/op_kind.hpp`.
- [ ] Decodificar `0x8D` com `mod=1/2` no `X86Lifter` e emitir no `CppEmitter`.
- [ ] Validar com testes no `ctest`.
