# Meta 26 — Status: Suporte a `movzx` / `movsx` & Extensões de Sinal/Zero no Lifter

> Info: [26_META_INFO](26_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar `MovzxRegReg` e `MovsxRegReg` em `include/lifter/enums/op_kind.hpp`.
- [ ] Implementar decodificação no `X86Lifter` e emissão no `CppEmitter`.
- [ ] Validar com testes no `ctest`.
