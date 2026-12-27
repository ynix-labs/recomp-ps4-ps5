# Status — Meta 344

## Estado: Em andamento

## Checklist
- [ ] Adicionar `0x1b93f0` ao manifesto cumulativo.
- [ ] Regenerar e compilar a build canônica única do Limbo.
- [ ] Executar CTest, medir cobertura e rodar o Limbo.
- [ ] Registrar o novo estado, atualizar documentação e publicar no GitHub.

## Evidência inicial
O runtime parou em `Unresolved JmpMemDisp at 0x193892`, destino guest `0x1b93f0`, com `this=0x1649B30` e vtable `0x502D10`. Ainda sem janela ou primeiro frame.
