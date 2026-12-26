# Status — Meta 286

## Estado: Em andamento

## Checklist
- [x] Confirmar que todos os destinos indiretos observados estão registrados: zero pendentes.
- [x] Registrar a falha atual em `0x362D40`, leitura de `0x4800044889E8C030`.
- [ ] Capturar os registradores guest no caminho efetivo de `sub_362CF4`.
- [ ] Confirmar a origem do ponteiro em `R15` e adicionar teste direcionado.
- [ ] Executar CTest, regenerar e executar Limbo; registrar o próximo avanço e primeiro frame.
- [ ] Atualizar documentação e publicar no GitHub.

## Resultado atual
O runtime chegou à fase em que não há alvos indiretos sem registro, mas ainda encerra com uma leitura guest inválida. A Meta 286 passa a investigar esse ponteiro; a captura em `sub_199180` permanece sem relação confirmada com a falha registrada em `0x362D40`.
