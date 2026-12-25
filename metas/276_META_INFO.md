# Meta 276 — Progresso do bootstrap do Limbo em `sub_2ed090`

## Objetivo
Rastrear o estado do bootstrap no caminho `sub_2ed090` e corrigir o primeiro bloqueio comprovado que impede a criação da janela gráfica do Limbo.

## Evidência inicial
- Depois da correção de LEA SIB da Meta 275, o executável PS4 permaneceu ativo durante o ensaio de 90 s sem erro fatal em stderr.
- O processo não criou janela gráfica nem mostrou primeiro frame.
- Amostras GDB da thread principal mostram a pilha `sub_2ed090` → `sub_2ecf00` → `sub_1654b0` → `sub_20` → `ps4_entry`.
- A thread principal continua consumindo CPU; é necessário distinguir iteração longa de loop sem progresso e verificar os registradores/estrutura guest envolvidos.

## Escopo
- Capturar o endereço guest e os valores de iteração ao entrar em `sub_2ed090`.
- Verificar se o percurso termina ou repete o mesmo nó/índice.
- Corrigir somente a causa confirmada, adicionar teste e repetir CTest, build e execução do Limbo.

## Critério de conclusão
O bootstrap sai do caminho bloqueado e cria uma janela Vulkan que apresenta o primeiro frame, ou a causa seguinte fica isolada com evidência reproduzível e teste regressivo.
