# Meta 23 — Status: Despacho de Funções por Endereço em `scePthreadCreate`

> Info: [23_META_INFO](23_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar registro de funções por endereço virtual no `SyncManager`.
- [ ] Conectar `scePthreadCreate` ao despacho real com `CpuContext` e pilha isolada.
- [ ] Emitir registro automático no `CppEmitter` e validar com testes no `ctest`.
