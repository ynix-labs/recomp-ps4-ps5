# Status — Meta 343

## Estado: Em andamento

## Checklist
- [ ] Adicionar `0x1b9810` ao manifesto cumulativo.
- [ ] Regenerar e compilar a build canônica única do Limbo.
- [ ] Executar CTest, medir cobertura e rodar o Limbo.
- [ ] Registrar o novo estado, atualizar documentação e publicar no GitHub.

## Evidência inicial
O runtime passou pelo alvo `0x197b80` e parou em `Unresolved CallMemDisp at 0x19387E`, destino guest `0x1b9810`. O log também imprimiu divergência de tamanho de shader 624/544; ainda não há evidência de que seja fatal. Sem janela ou primeiro frame.
