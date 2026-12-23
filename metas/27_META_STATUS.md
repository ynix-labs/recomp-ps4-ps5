# Meta 27 — Status: Despacho de `syscall` Orbis OS & `sceKernelClockGettime`

> Info: [27_META_INFO](27_META_INFO.md) | Próxima Meta: [28_META_INFO](28_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] `sceKernelClockGettime` e `sceKernelGettimeofday` implementados em [orbis_hle.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/runtime/orbis_hle.cpp) e registrados no [nid_resolver.cpp](file:///V:/projetos/C++/Ynix%20Recomp%20PS4/src/loader/nid_resolver.cpp).
- [x] Despacho de *syscalls* (`sys_read=3`, `sys_open=5`, `sys_close=6`, `sys_clock_gettime=232`, `sys_lseek=478`) conectado em `orbis_syscall`.
- [x] Testes validados em `runtime_av_tests` (**5/5 testes passando** no `ctest`).
