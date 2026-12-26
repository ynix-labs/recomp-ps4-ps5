# Status — Meta 307

## Estado: Em andamento

## Checklist
- [x] Registrar a leitura inválida em `0x2df2ff` e os quatro destinos virtuais observados.
- [x] Confirmar que o ponto de falha usa `call [RAX+40]` em `sub_2df2f0`.
- [x] Testar a geração com os quatro destinos e medir regressão: a execução voltou para `0x1bb133`.
- [x] Testar novamente sem esses quatro endereços, usando seeds extraídos das metas: a configuração ainda não reproduz a execução anterior e voltou para `0x1bb133`.
- [x] Capturar no GDB a cadeia de chamadas até `sub_1baf20`, `RCX=0x5245204c` e o endereço calculado `0x14a749878` em `0x1bb133`.
- [ ] Recuperar uma lista de seeds reproduzível e explicar os argumentos textuais recebidos por `sub_1baf20`.
- [ ] Determinar por que os destinos `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940` não foram registrados na configuração que passou por `0x2df2ff`.
- [ ] Corrigir a causa, validar CTest e recompilar a build canônica.
- [ ] Executar novamente e atualizar documentação antes de publicar.
