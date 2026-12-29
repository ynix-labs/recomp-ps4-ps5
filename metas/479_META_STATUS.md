# Status — Meta 479

## Estado: Concluída (100%)

- [x] Identificar `3qxgM4ezETA` como `scePthreadAttrSetaffinity`.
- [x] Capturar os argumentos observados no guest e a falha paralela da thread.
- [x] Confirmar que `rsi` é a máscara escalar (o Limbo passa `0x63`) e implementar validação segura.
- [x] Testar resolver/handler; CTest passou 6/6.
- [x] Build canônica terminou com `limbo: 0`; runtime passou pelo setter e avançou.
- [x] Criar Meta 480 e atualizar docs antes da publicação.

## Resultado medido

- Novo bloqueio: `scePthreadAttrSetschedpolicy` em `0x511AE8`. A falha de thread observada na Meta 478 não reapareceu.
