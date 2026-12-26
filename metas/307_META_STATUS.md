# Status — Meta 307

## Estado: Em andamento

## Checklist
- [x] Registrar a leitura inválida em `0x2df2ff` e os quatro destinos virtuais observados.
- [x] Confirmar que o ponto de falha usa `call [RAX+40]` em `sub_2df2f0`.
- [ ] Capturar registradores e origem do objeto antes da leitura inválida.
- [ ] Determinar por que os destinos `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940` não foram registrados.
- [ ] Corrigir a causa, validar CTest e recompilar a build canônica.
- [ ] Executar novamente e atualizar documentação antes de publicar.
