# Meta 367 — Resolver o import libkernel `_is_signal_return`

## Objetivo

Resolver o NID `crb5j7mkk1c` (`_is_signal_return`) observado no slot `0x628808` durante o bootstrap do Limbo.

## Evidência

- A Meta 366 implementou `sceKernelGetModuleInfoFromAddr`; o runtime passou por esse import.
- A execução parou no import `crb5j7mkk1c#A#B`, com `RDI=0x5C7F9B`, `RSI=0x263FFD0` e o terceiro argumento nulo.
- Referências públicas identificam o símbolo como `_is_signal_return` e indicam resposta `false` quando o runtime não entrega sinais guest: [ps4_core](https://github.com/HayatoG/ps4_core/blob/main/docs/LIBRARIES.md) e [shadPS4](https://github.com/shadps4-emu/shadPS4/issues/306).

## Escopo

Adicionar a resolução PS4 para `_is_signal_return` com comportamento coerente com o runtime (não há trampoline de sinal guest), cobrindo NID e retorno zero em teste. Manter a implementação separada dos imports de introspecção de módulo.

## Critérios de conclusão

- O NID resolve para `_is_signal_return` no perfil Orbis PS4.
- A função HLE retorna falso/zero e possui teste de regressão.
- CTest passa 6/6; build canônica do Limbo termina com código 0; runtime ultrapassa o import ou registra o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
