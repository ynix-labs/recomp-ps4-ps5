# Meta 276 — Progresso do bootstrap do Limbo em `sub_2ed090`

## Objetivo
Rastrear o estado do bootstrap no caminho `sub_2ed090` e corrigir o primeiro bloqueio comprovado que impede a criação da janela gráfica do Limbo.

## Evidência inicial
- Depois da correção de LEA SIB da Meta 275, o executável PS4 permaneceu ativo durante o ensaio de 90 s sem erro fatal em stderr.
- O processo não criou janela gráfica nem mostrou primeiro frame.
- Amostras GDB da thread principal mostram a pilha `sub_2ed090` → `sub_2ecf00` → `sub_1654b0` → `sub_20` → `ps4_entry`.
- Breakpoints repetidos em `sub_2ed090+922` mostram o mesmo estado guest em hits consecutivos: `RCX=0x5700A0`, `RDX=0x570090`, `RDI=0x2800`, `RSI=0x156E93C`. O dword da chave em `RSI` também é `0x2800`.
- Na entrada do helper, o global `0x56EFC0` vale `0x192D00` e o byte de guarda em `0x56EFC8` vale `1`. A busca em árvore é o caminho a investigar; confirmar a relação desses nós antes de alterar a implementação.

## Escopo
- Confirmar qual comparação guest corresponde ao offset host `+922` e mapear os campos do nó em `0x570090`/`0x5700A0`.
- Verificar por que a busca repete o mesmo estado e de onde vêm os ponteiros da árvore.
- Corrigir somente a causa confirmada, adicionar teste e repetir CTest, build e execução do Limbo.

## Critério de conclusão
O bootstrap sai do caminho bloqueado e cria uma janela Vulkan que apresenta o primeiro frame, ou a causa seguinte fica isolada com evidência reproduzível e teste regressivo.
