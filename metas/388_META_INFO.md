# Meta 388 — Manter a memória guest viva até o fim das threads do Limbo

## Objetivo

Impedir que a memória guest seja destruída enquanto workers criados por `scePthreadCreate` ainda estão executando após o retorno do entrypoint do Limbo.

## Evidência

- Meta 387 registrou o destino virtual `0x2F7C0`; o runtime passou da chamada anterior em `0x2F39B`.
- O worker `0x2F390` avançou até `0x2F82D`, entrou em `scePthreadMutexLock` e tentou escrever o mutex no endereço de stack `0x1EBBFA8`.
- A execução terminou com `Virtual address below mapped memory base` depois de o entrypoint guest retornar; o worker ainda estava ativo durante o shutdown. Contadores: `window=1 submits=0 packets=0 draws=0 flips=0`.

## Critérios

- Fazer o runtime manter viva a `MemorySpace` enquanto threads guest continuam executando.
- Testar o encerramento/espera de threads em CTest.
- Gerar e compilar a build canônica do Limbo e executar novamente.
- Atualizar o diagnóstico com os contadores de vídeo; primeiro frame só é considerado alcançado com flip confirmado.
