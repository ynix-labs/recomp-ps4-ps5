# Meta 195 — Mapeamento da imagem gerada

## Objetivo
Corrigir a inicialização dos executáveis gerados PS4 e PS5 para mapear os segmentos ELF no intervalo de memória guest.

## Evidência inicial
- Os dois executáveis gerados encerraram com `Virtual address below mapped memory base`.
- O emissor fixa a base em `0x400000` e o tamanho em 16 MiB, enquanto os jogos possuem segmentos iniciados em zero e endereços acima desse intervalo.

## Critérios
- Calcular a base e o tamanho da memória a partir dos segmentos, reservando espaço de pilha.
- Cobrir o layout com teste de geração e execução e validar os dois jogos.
- Executar `ctest`, medir coverage e recompilar os dois projetos na pasta `build`.

> Meta criada antes da implementação e do próximo push.

## Resultado
- O emissor calcula a extensão dos segmentos e reserva 16 MiB para a execução. O ponto de entrada é escolhido pelo endereço ELF.
- O teste de ponta a ponta executa uma imagem com segmento iniciado em zero.
- `ctest` 5/5 e builds gerados PS4/PS5 passaram. Coverage permanece em 178/830 e 185/664 NIDs.
- O PS4 agora executa até retornar 1 com chamadas indiretas não resolvidas. O PS5 alcança uma leitura fora da memória em `sub_7abe60`. A execução estável dos jogos permanece pendente.
- As exceções de memória agora informam o endereço acessado e verificam overflow de tamanho.
