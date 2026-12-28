# Meta 390 — Registrar eventos gráficos durante a sessão ativa do Limbo

## Objetivo

Emitir diagnóstico de registro de buffers, submissão GNM e flips enquanto o Limbo continua ativo, para identificar onde o primeiro frame deixa de avançar.

## Evidência

- A Meta 389 registrou os callsites de espera e sinal sem alterar a sincronização.
- `handle=0x1A` recebeu dois sinais em `guest_pc=0x19616C` pela thread `0x12`; a thread `0x1C` consumiu ambos em `guest_pc=0x196079` e iniciou uma terceira espera.
- Threads `0x13`–`0x18` aguardaram `handle=0x10` em `0x196079`; nenhuma chamada de sinal para esse handle apareceu nos 30 segundos observados.
- Não houve `sceVideoOutRegisterBuffers` ou `sceGnmSubmitCommandBuffers` visível no log de runtime; a captura termina pelo timeout antes de um resumo de shutdown.

## Critérios

- Registrar chamadas e parâmetros de `sceVideoOutRegisterBuffers` e `sceGnmSubmitCommandBuffers` com o guest PC.
- Registrar o contador de flips no momento em que a aplicação submete um frame.
- Validar CTest, compilar o executável canônico e executar o Limbo para medir o caminho gráfico.
