# Status — Meta 283

## Estado: Em andamento

## Checklist
- [x] Capturar a pilha em `sub_2ed090` após a Meta 282.
- [x] Confirmar que a rotina verifica `[node+0x19] != 0` para reconhecer sentinela.
- [x] Registrar o sentinela em `0x800`, os links para a raiz `0x5700C0` e o byte zero em `0x819`.
- [ ] Rastrear inicialização e escritas em `0x819` até a instrução responsável.
- [ ] Corrigir a causa e adicionar um teste reproduzível.
- [ ] Rodar CTest, cobertura, geração, build e execução do Limbo; registrar o resumo.
- [ ] Atualizar documentos e publicar no GitHub.
