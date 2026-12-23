# Meta 32 — Carregamento de Módulos PRX / SPRX e Resolução Dinâmica (`sceKernelLoadStartModule`)

## Objetivo
Implementar o suporte ao carregamento e registro de módulos dinâmicos (`.prx` / `.sprx`) e stubs HLE `sceKernelLoadStartModule` / `sceKernelStopUnloadModule` / `sceKernelDlsym`, permitindo que jogos PS4 carreguem bibliotecas auxiliares em tempo de execução e resolvam símbolos exportados.

## Escopo Técnico
1. **Gerenciador de Módulos (`ModuleManager` ou extensão em `SyncManager` / `NidResolver`):**
   - Registrar módulos carregados com `handle` único, caminho virtual e tabela de símbolos exportados.
2. **Stubs HLE em `orbis_hle` (`include/runtime/orbis_hle.hpp` / `src/runtime/orbis_hle.cpp`):**
   - `sceKernelLoadStartModule(path, args, argp, flags, opts, res)` -> carrega módulo HLE ou binário no VFS e retorna `handle >= 1`.
   - `sceKernelStopUnloadModule(handle, args, argp, flags, opts, res)` -> descarrega módulo e retorna `0`.
   - `sceKernelDlsym(handle, symbol, addr_out)` -> resolve símbolo via tabela do módulo ou `NidResolver`, gravando o endereço em `addr_out`.
3. **Resolução de NIDs (`src/loader/nid_resolver.cpp`):**
   - Registrar `sceKernelLoadStartModule`, `sceKernelStopUnloadModule` e `sceKernelDlsym` em `libkernel`.
4. **Testes (`tests/test_runtime_av.cpp`):**
   - Validar ciclo de vida de módulo (`LoadStartModule`, `Dlsym`, `StopUnloadModule`).

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
