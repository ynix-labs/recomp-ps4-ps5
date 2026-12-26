# Status — Meta 309

## Estado: Em andamento

## Checklist
- [x] Reproduzir a falha de `trace limbo` com a raiz do projeto contendo espaços.
- [x] Confirmar que a ferramenta retorna 0 mesmo com erro ao abrir o script GDB.
- [x] Corrigir a chamada do GDB para usar caminho relativo sem espaços e manter o working directory do Limbo.
- [x] Adicionar testes para caminho com espaços e propagação de falha do GDB.
- [x] Executar testes de ferramentas (10/10), CTest (6/6) e `trace limbo`; o trace abre e mostra pilha sem erro de caminho.
- [x] Atualizar a documentação e publicar a meta concluída no GitHub.

## Evidência da execução
- `python tools/ynix_query.py trace limbo` retornou 0 e mostrou a pilha `sub_199180 -> sub_193770 -> sub_48db0 -> sub_20 -> ps4_entry -> main`.
- O teste de falha simulada confirma que um retorno GDB diferente de zero vira exceção e a CLI retorna código 1.
