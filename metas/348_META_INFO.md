# Meta 348 — Rastrear o global não inicializado antes da chamada virtual em `0x318c5`

## Objetivo

Demonstrar por que o global guest `0x516e28` segue zerado no caminho de `sub_31880`, corrigir a causa raiz e avançar a execução do Limbo além da chamada virtual inválida em `guest_pc=0x318c5`.

## Evidência atual

- A execução chega a `sub_31880` e lê zero do global guest `0x516e28`.
- A instrução seguinte lê oito bytes em guest address `0x0`, cujo conteúdo começa por `"/libexec"`; esses bytes passam a ser tratados como ponteiro de vtable.
- A chamada indireta pelo slot `+0x60` falha em `guest_pc=0x318c5`.
- Foram registrados os NIDs `fZo48un7LK4` (`sceSystemServiceParamGetInt`), `I88KChlynSs` (`sceErrorDialogInitialize`) e `0aR2aWmQal4` (`sceNpCommerceDialogInitialize`). A cobertura do SELF indica 148/547 NIDs resolvidos, mas ainda não há evidência de que esses três handlers rodem no caminho que falha.
- O aviso de shader de 624 bytes versus tamanho de programa de 8720 bytes permanece, separado da falha atual.

## Escopo

Rastrear as referências e os caminhos de inicialização do global `0x516e28`, confirmar qual ramo de execução deveria escrevê-lo e corrigir somente a causa demonstrada. Validar com teste direcionado quando aplicável, CTest, build canônica, cobertura e nova execução do Limbo.

## Critérios de conclusão

- A origem do global zerado está demonstrada por código ou evidência de execução.
- A causa é corrigida e coberta por teste quando aplicável.
- Build, CTest, cobertura e execução do Limbo são medidos; documentar o resultado e publicar no GitHub sem alegar primeiro frame sem observação direta.
