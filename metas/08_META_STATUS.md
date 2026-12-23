# Meta 08 — Status: Pipeline Unificado de Empacotamento Final (`.exe` + `data.pak`)

> Info: [08_META_INFO](08_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Conectar `VfsDevice::mount_pak` no `main()` gerado pelo `CppEmitter` usando a chave derivada da build.
- [ ] Adicionar opção `--pack-assets <dir>` / `--build-exe` no `ps4recomp`.
- [ ] Criar teste integrado que compila e executa um `.exe` recompilado lendo seu `data.pak` criptografado.
