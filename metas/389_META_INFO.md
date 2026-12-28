# Meta 389 — Localizar a espera guest que mantém o Limbo ativo

## Objetivo

Registrar o endereço guest e o handle em cada espera/sinal de semáforo para identificar por que o worker do Limbo continua aguardando sem chegar ao primeiro flip.

## Evidência

- A Meta 388 manteve as threads guest e sua `MemorySpace` vivas durante a execução.
- O runtime passou 30 segundos sem erro de thread; `tools/ynix_query.py run limbo --seconds 30` encerrou com timeout 124.
- Durante o intervalo, o log registrou duas esperas em `sceKernelWaitSema` para o handle `0x1A`; não houve resumo final nem flip confirmado.
- `sceKernelWaitSema` aparece nos callsites guest `0x196079` e `0x1960C4`; a origem exata da espera `0x1A` ainda precisa ser observada no runtime.

## Critérios

- Incluir `guest_pc`, handle e quantidade nos logs de espera e sinal de semáforo.
- Validar que os eventos de log preservam os valores e não alteram a sincronização.
- Executar novamente o Limbo e registrar o callsite de espera, o sinal correspondente e o progresso de VideoOut.
