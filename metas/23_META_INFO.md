# Meta 23 — Info: Despacho de Funções por Endereço em `scePthreadCreate`

> Índice: [Metas](README.md) | Status: [23_META_STATUS](23_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Permitir que `scePthreadCreate` execute funções recompiladas reais passadas por endereço virtual (`rdx = start_routine`), registrando automaticamente no `CppEmitter` uma tabela de despacho (`addr -> fn(ctx, mem)`) para que *threads* secundárias de jogos (áudio, física, render) executem código recompilado com sua própria pilha e `CpuContext`.

## Escopo Planejado
- Registro de funções recompiladas por endereço virtual no `SyncManager` (`register_function` / `invoke_function`).
- Emissão automática do registro de funções no `main()` gerado pelo `CppEmitter`.
- Execução da rotina na `std::thread` criada por `scePthreadCreate` e testes no `runtime_av_tests`.
