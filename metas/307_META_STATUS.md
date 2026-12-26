# Status — Meta 307

## Estado: Em andamento

## Checklist
- [x] Reproduzir o erro atual em `0x1bb133` na build canônica do Limbo.
- [x] Confirmar no runtime que a vtable `0x502ef0` aponta para `sub_1baf20` no slot `+0x20`.
- [x] Capturar desde `ps4_entry` as mudanças de vptr do objeto `0x1616850` até o valor final `0x502ef0`.
- [x] Capturar os argumentos ASCII que formam `textures.gnf` e calcular a leitura inválida `0x1cef734bc`.
- [x] Confirmar zero destinos indiretos sem registro no resumo do runtime.
- [x] Reexecutar CTest sem concorrência: 6/6 passaram.
- [x] Medir a cobertura do SELF: 99,5989% decodificada, 145/547 NIDs resolvidos.
- [ ] Rastrear a origem e o layout do registro percorrido por `sub_1a9650`.
- [ ] Provar se as três escritas de vptr são inicialização normal ou estado incorreto do objeto.
- [ ] Corrigir a causa sem ignorar o acesso inválido, recompilar e validar CTest.
- [ ] Executar novamente o Limbo, registrar o próximo gargalo e verificar se há primeiro frame.
- [ ] Atualizar a documentação e publicar a meta concluída no GitHub.
