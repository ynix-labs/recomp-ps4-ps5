# Meta 25 — Status: Semântica de 32 bits (*Zero-Extension*) & Flags `CF` no Lifter

> Info: [25_META_INFO](25_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar `is_64bit` em `DecodedInsn` e mascaramento `uint32_t` no `CppEmitter`.
- [ ] Atualizar `ctx.cf` em `cmp` e adicionar `JbRel`/`JaeRel`/`JbeRel`/`JaRel`.
- [ ] Validar com testes no `ctest`.
