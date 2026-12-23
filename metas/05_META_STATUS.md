# Meta 05 — Status: Empacotamento Compactado & VFS Nativo

> Info: [05_META_INFO](05_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Definir especificação binária do container `.pak` (cabeçalho, tabela de índices, compressão e chave por jogo).
- [ ] Implementar módulo `vfs` / empacotador `.pak` com testes unitários.
- [ ] Integrar `sceKernelOpen` / `sceKernelRead` / `sceKernelClose` no `orbis_runtime` lendo do VFS.
- [ ] Atualizar `--pkg-recomp` para gerar `<Jogo>.exe` + `data.pak` na pasta final.
