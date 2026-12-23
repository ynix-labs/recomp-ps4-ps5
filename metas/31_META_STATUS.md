# Status — Meta 31

## Estado: Concluída (100%)

## Checklist
- [x] Integrar `stat` e `fstat` ao `VfsDevice`.
- [x] Implementar `sceKernelWrite`, `sceKernelStat` e `sceKernelFstat` (completando `Open`/`Read`/`Lseek`/`Close` + syscalls `4`/`188`/`189`).
- [x] Registrar os NIDs/símbolos no `NidResolver`.
- [x] Adicionar testes em `test_runtime_av.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
