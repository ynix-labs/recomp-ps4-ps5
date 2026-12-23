# Meta 175 — libc HLE `catchReturnFromMain`

## Objetivo
Resolver o NID pendente `XKRegsFpEpk` do grupo `libc/libc.prx`, identificado como `catchReturnFromMain` na documentação do formato ELF da OpenOrbis.

## Medição inicial
- Coverage PPSA21703: 95,4509%; 128/664 NIDs resolvidos.
- O grupo `libc/libc.prx` tem 97 imports pendentes; `XKRegsFpEpk#j#j` é o primeiro da lista.

## Escopo
1. Confirmar o comportamento necessário do helper de retorno do entry point e implementar HLE explícita.
2. Testar resolução do NID e retorno do stub.
3. Rodar build/ctest e medir a resolução de NIDs de PPSA21703.
