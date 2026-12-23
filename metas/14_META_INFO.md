# Meta 14 — Info: Sistema de Logs, Diagnóstico & Perfilamento do Runtime

> Índice: [Metas](README.md) | Status: [14_META_STATUS](14_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Criar um sistema estruturado de *logging* e telemetria no `orbis_runtime` (níveis `Trace`, `Info`, `Warn`, `Error`, contadores de chamadas HLE e *syscalls* não implementadas) para facilitar a depuração de binários comerciais recompilados, com toda documentação e comentários em PT-BR.

## Escopo Planejado
- Tipos `LogLevel` e `RuntimeTelemetry` em `include/runtime/types/`.
- Classe `RuntimeLogger` em `include/runtime/logger.hpp` e `src/runtime/logger.cpp`.
- Contabilização de chamadas HLE e *syscalls* desconhecidas no `orbis_hle`.
- Testes unitários no `runtime_av_tests` validando níveis de log e telemetria.
