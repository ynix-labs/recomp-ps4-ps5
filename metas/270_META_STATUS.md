# Status — Meta 270

## Estado: Em andamento

## Checklist
- [x] Identificar a origem do valor `/libexec`: `sub_184da0` deixa vazia a sequência criada a partir de `Config`; `sub_188720` então chama `sub_189720` com índice zero e base nula.
- [ ] Corrigir a construção ou o tratamento da sequência vazia sem mascarar a leitura inválida.
- [ ] Adicionar teste de regressão e passar as seis suítes CTest.
- [ ] Regenerar/recompilar e executar o Limbo; registrar o próximo bloqueio.
