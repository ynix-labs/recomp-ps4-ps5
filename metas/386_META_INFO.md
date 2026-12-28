# Meta 386 — Corrigir sincronização e pilhas dos workers Limbo

## Objetivo

Corrigir o HLE de semáforos e a alocação de pilhas de `scePthreadCreate` para que os workers do Limbo respeitem o estado de sincronização e não compartilhem a mesma pilha guest.

## Evidência

- Meta 385 registrou as entradas `0x195820` e `0x2F390`; ambas são geradas e registradas no `SyncManager`.
- As seis threads em `0x195820` usam pilhas guest distintas; `scePthreadCreate` também lê o tamanho configurado no atributo.
- A chamada guest de `sceKernelCreateSema` usa `RCX=initCount` e `R8=maxCount`. O HLE lia `RDX`/`RCX`, criando o semáforo com contagem 1 em vez de 0.
- Com a assinatura corrigida, os workers passam por `0x195A54`; a execução avança até outro alvo ausente (`0x2F7C0`) em `0x2F39B`.
- Nenhum primeiro frame foi confirmado.

## Critérios

- Corrigir a ordem dos argumentos do HLE `sceKernelCreateSema` e validar um semáforo criado inicialmente zerado.
- Alocar uma pilha guest exclusiva por thread e respeitar o tamanho configurado no atributo.
- Passar CTest, compilar a build canônica e executar o Limbo para medir o próximo ponto alcançado.
