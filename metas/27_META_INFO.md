# Meta 27 — Info: Despacho de `syscall` Orbis OS & `sceKernelClockGettime`

> Índice: [Metas](README.md) | Status: [27_META_STATUS](27_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Conectar o `orbis_syscall` a uma tabela real de *syscalls* do FreeBSD/Orbis OS (como `sys_read=3`, `sys_open=5`, `sys_close=6`, `sys_lseek=478`, `sys_clock_gettime=232`) e implementar `sceKernelClockGettime` / `sceKernelGettimeofday` para temporização precisa de *game loops* 2D/3D.

## Escopo Planejado
- Despacho de *syscalls* conhecidas em `orbis_syscall` (`src/runtime/orbis_hle.cpp`).
- Stubs `sceKernelClockGettime` e `sceKernelGettimeofday` + registro no `NidResolver`.
- Testes unitários no `runtime_av_tests`.
