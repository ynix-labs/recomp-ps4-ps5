# Meta 156 — Diagnóstico guest `abort`

## Objetivo
Resolver o import PS5 `abort` (NID `L1SBTkC+Cvw`) com diagnóstico de encerramento anormal guest e retorno de erro controlado ao runtime.

## Escopo
1. Registrar o NID real observado em `PPSA21703/eboot.bin`.
2. Emitir diagnóstico guest sem encerrar o processo host e retornar estado de falha.
3. Testar resolução e comportamento; build, `ctest` e nova medição PS5.
