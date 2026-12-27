# Meta 350 — Validar a publicação reentrante do objeto Limbo

## Objetivo

Determinar se publicar o objeto recém-alocado em `0x516e28` antes de chamar seu construtor resolve a reentrada em `sub_31880`, sem alterar os demais globais observados.

## Evidência inicial

- `sub_289d0` recebe o objeto alocado, chama `sub_46d60` e grava o ponteiro em `0x516e28` apenas após o retorno.
- Durante `sub_46d60`, a pilha reentra em `sub_31880`; essa rotina lê `0x516e28` e falha no despacho virtual em `0x318c5` quando o valor é zero.
- Um experimento anterior também escreveu em `0x515260` e `0x515258` com o mesmo ponteiro. Ele avançou, mas não provou que essas duas escritas eram corretas; elas foram removidas.

## Escopo

Testar apenas a publicação antecipada de `0x516e28` no binário gerado local, coletar o primeiro ponto de falha subsequente e então decidir se há evidência suficiente para uma correção permanente no gerador/runtime. Não tratar o experimento em arquivo gerado como correção final.

## Critérios de conclusão

- A execução demonstra se a reentrada deixa de ler zero em `0x516e28`.
- Qualquer endereço seguinte é diagnosticado sem atribuir ao objeto globais de identidade desconhecida.
- Correção permanente, testes, build canônico, CTest, medição de cobertura e documentação são atualizados antes do push.
- Não declarar primeiro frame sem comprovação direta.
