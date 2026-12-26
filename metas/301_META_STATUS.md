# Status — Meta 301

## Estado: Em andamento

## Checklist
- [x] Capturar o endereço e a expressão de memória que falham em `0x1bb133`.
- [x] Registrar `RBX`, `RCX` e os demais argumentos via GDB.
- [x] Confirmar que a vtable guest seleciona `sub_1baf20` no slot `+0x20`.
- [x] Reproduzir a falha com `data.pak` montado e zero alvos indiretos desconhecidos.
- [x] Confirmar a falha inicial de `/app0/Textures/White.gnf`; a Meta 302 agora retorna o descritor 103, mas a falha em `0x1bb133` permanece.
- [ ] Rastrear por que o registro de argumentos contém fragmentos de texto para o método selecionado.
- [ ] Validar a estrutura e o significado do índice.
- [ ] Corrigir a causa e adicionar teste direcionado.
- [ ] Executar CTest e regenerar/executar o Limbo uma vez.
- [ ] Atualizar documentação e publicar no GitHub.
