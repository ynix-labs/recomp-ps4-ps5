# Status — Meta 304

## Estado: Em andamento

## Checklist
- [x] Confirmar que o runtime passou de `0x7f0ce` após decodificar `ADD AL, imm8`.
- [x] Registrar a leitura inválida `0x56415741e58948b5` em `0x2fde3` e 12 destinos indiretos sem registro.
- [ ] Capturar registradores e objeto no `call` indireto em `0x2fde3`.
- [ ] Identificar a causa e implementar a correção mínima com teste.
- [ ] Executar CTest, build canônica e Limbo.
- [ ] Atualizar documentação e publicar no GitHub.
