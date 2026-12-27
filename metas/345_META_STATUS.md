# Status — Meta 345

## Estado: Em andamento

## Checklist
- [ ] Adicionar `0x6fd20` ao manifesto cumulativo.
- [ ] Regenerar e compilar a build canônica única do Limbo.
- [ ] Executar CTest, medir cobertura e rodar o Limbo.
- [ ] Registrar o novo estado, atualizar documentação e publicar no GitHub.

## Evidência inicial
O runtime parou em `Unresolved CallMemDisp at 0x6A6C5`, destino guest `0x6FD20`, com `this=0x4F40` e vtable `0x4F34C0`. Ainda sem janela ou primeiro frame.
