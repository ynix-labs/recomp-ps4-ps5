# Meta 29 — Info: Funções `libc` Essenciais (`memcpy`, `memset`, `memcmp`, `strcmp`)

> Índice: [Metas](README.md) | Status: [29_META_STATUS](29_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Implementar no `orbis_hle` e registrar no `NidResolver` as operações de memória e *strings* mais chamadas por qualquer jogo C/C++ de PS4 (`memcpy`, `memset`, `memcmp`, `strcmp`), operando diretamente sobre a `MemorySpace` do runtime.

## Escopo Planejado
- Stubs `scec_memcpy`, `scec_memset`, `scec_memcmp` e `scec_strcmp` em `include/runtime/orbis_hle.hpp` / `src/runtime/orbis_hle.cpp`.
- Registro dos respectivos NIDs/símbolos no `NidResolver`.
- Testes automatizados no `runtime_av_tests`.
