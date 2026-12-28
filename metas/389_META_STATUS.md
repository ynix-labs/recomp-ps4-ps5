# Status — Meta 389

## Estado: Concluída (100%)

- [x] Registrar callsite guest, handle, thread e quantidade em esperas/sinais.
- [x] Validar a instrumentação; CTest passou sem mudança na sincronização.
- [x] Rodar o Limbo e medir sinais e esperas.
- [x] Atualizar documentação e abrir a Meta 390 antes da publicação.

## Medição inicial

- `handle=0x1A` recebeu dois sinais em `guest_pc=0x19616C`, thread `0x12`.
- A thread `0x1C` consumiu os dois em `guest_pc=0x196079` e iniciou uma terceira espera.
- Threads `0x13`–`0x18` aguardaram `handle=0x10` em `0x196079`; não apareceu sinal para esse handle no intervalo de 30 segundos.
- Timeout do harness: código `124`; não houve exceção de thread.
- Primeiro frame: não confirmado.
