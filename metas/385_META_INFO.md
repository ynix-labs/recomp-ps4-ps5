# Meta 385 — Registrar os workers do main do Limbo

## Objetivo

Identificar por que o `main` do Limbo retornava sem alcançar `sceGnmSubmitCommandBuffers` e corrigir o despacho dos workers guest criados durante a inicialização.

## Evidência

- Meta 384 ativa a janela nativa Win32 (`window=1`).
- O resumo registra `submits=0 packets=0 draws=0 flips=0` e `HLE=510`.
- O processo termina em `guest_pc=0x38AF4B` com RAX=0, depois de executar callbacks de saída.
- Ainda não há primeiro frame confirmado.
- O trace mostrou seis `scePthreadCreate` com entrada `0x195820` sem função registrada; o HLE retornava imediatamente nesses workers.
- As entradas `0x195820` e `0x2F390` foram adicionadas ao manifesto persistente de seeds. A geração passou a emitir e registrar ambas.
- Com `0x195820` executando, o processo avançou até uma chamada indireta inválida em `0x195A54`; esse novo bloqueio foi separado na Meta 386.

## Critérios

- Identificar por que `scePthreadCreate` fazia os workers retornarem sem executar código guest.
- Gerar e registrar as duas entradas guest observadas como seeds persistentes.
- Passar CTest, compilar a build canônica e executar o Limbo para medir o próximo bloqueio.
