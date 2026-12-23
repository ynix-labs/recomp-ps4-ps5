# Meta 15 — Status: Modo Dev no VFS (Sem Criptografia) & Threads Reais (`scePthreadCreate`)

> Info: [15_META_INFO](15_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Adicionar `VfsDevice::mount_directory` para leitura de `/app0` solto em modo dev.
- [ ] Implementar `scePthreadCreate`, `scePthreadJoin` e `scePthreadSelf` no `SyncManager` / `orbis_hle` + `NidResolver`.
- [ ] Validar com testes no `ctest`.
