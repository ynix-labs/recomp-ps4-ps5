# Meta 427 — Respeitar o endereço de retorno após call em blocos sobrepostos

## Objetivo

Fazer o C++ emitido saltar ao endereço de retorno guest (`address + length`) quando a ordem linear das instruções levantadas coloca um bloco sobreposto imediatamente depois de um call.

## Evidências

- A build da Meta 426 ultrapassou `0x29DB1 → 0x2F45D0` e o runtime terminou numa leitura inválida em `guest_pc=0x216469`.
- O C++ gerado mostra `call` de cinco bytes em `0x216465`, com endereço de retorno `0x21646A`, mas continua pela sequência em `0x216466` e `0x216468–0x216469`, que sobrepõe o imediato do call.
- A instrução válida de continuação está em `0x21646A`; o fallthrough precisa ser explícito quando não é a próxima entrada linear do lifted function.

## Critérios

- Emitir uma label e `goto` para `address + length` após call quando o fallthrough existe no lifted function, mas não é a próxima instrução enumerada.
- Adicionar teste de regressão com instruções sobrepostas depois de um call e validar a ordem de emissão.
- Passar CTest, regenerar/compilar a build canônica e medir o runtime até o próximo bloqueio.
- Atualizar a documentação e publicar o estado medido no GitHub.

## Limite

Esta correção só trata a continuação guest após call em funções levantadas com blocos sobrepostos; não comprova primeiro frame.
