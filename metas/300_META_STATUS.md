# Status — Meta 300

## Estado: Em andamento

## Checklist
- [x] Capturar a falha em `guest_pc=0x1a62fd` e localizar o dereference em `[RDI+0x28]`.
- [x] Relacionar a função `0x1a62f0` à chamada indireta em `0x3bf39`.
- [ ] Inspecionar a origem de `RCX` e o valor lido em `[RCX]`.
- [ ] Corrigir a origem do ponteiro inválido.
- [ ] Adicionar teste direcionado e executar CTest.
- [ ] Regenerar e executar o Limbo uma vez, registrar o próximo estado.
- [ ] Atualizar documentação e publicar no GitHub.
