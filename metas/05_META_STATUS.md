# Meta 05 — Status: Empacotamento Criptografado & VFS Nativo

> Info: [05_META_INFO](05_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Definir formato binário do `.pak` (cabeçalho, índice criptografado, blocos comprimidos + AEAD 256-bit).
- [ ] Implementar módulo `crypto` / `vfs` com ChaCha20-Poly1305 (ou AES-256-GCM) e testes de integridade/chave inválida.
- [ ] Integrar derivação de chave protegida no `CppEmitter` para o `.exe` gerado.
- [ ] Implementar `sceKernelOpen` / `sceKernelRead` / `sceKernelLseek` / `sceKernelClose` no `orbis_runtime` lendo exclusivamente em RAM do `.pak`.
- [ ] Atualizar `--pkg-recomp` para gerar `<Jogo>.exe` + `data.pak` criptografado na pasta final.
