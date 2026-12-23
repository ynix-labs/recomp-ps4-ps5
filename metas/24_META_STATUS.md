# Meta 24 — Status: Despacho Dinâmico em `call reg` via Tabela de Funções

> Info: [24_META_INFO](24_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Emitir despacho via `SyncManager::find_function` para `OpKind::CallReg` no `CppEmitter`.
- [ ] Registrar aviso no `RuntimeLogger` para alvos indiretos não encontrados.
- [ ] Validar com testes no `ctest`.
