# Meta 31 — Sistema de Arquivos Orbis OS (`sceKernelOpen`, `Read`, `Write`, `Lseek`, `Close`, `Stat`)

## Objetivo
Implementar os stubs HLE de I/O de arquivos do `libkernel` no módulo `runtime` (`sceKernelOpen`, `sceKernelRead`, `sceKernelWrite`, `sceKernelLseek`, `sceKernelClose`, `sceKernelStat` e `sceKernelFstat`) integrados ao `VfsDevice`, permitindo que jogos recompilados abram, leiam e consultem metadados de arquivos em `MemorySpace`.

## Escopo Técnico
1. **Tabela de Descritores (`FileTable` ou integração em `VfsDevice`):**
   - Mapear descritores de arquivo (`fd >= 3`, reservando `0/1/2` para `stdin/stdout/stderr`) com cursor de leitura/escrita e modo de abertura.
2. **Stubs HLE em `orbis_hle` (`include/runtime/orbis_hle.hpp` / `src/runtime/orbis_hle.cpp`):**
   - `sceKernelOpen(path, flags, mode)` -> retorna `fd` ou erro negativo (`-ENOENT`).
   - `sceKernelRead(fd, buf, nbytes)` / `sceKernelWrite(fd, buf, nbytes)`.
   - `sceKernelLseek(fd, offset, whence)` (`SEEK_SET=0`, `SEEK_CUR=1`, `SEEK_END=2`).
   - `sceKernelClose(fd)` e `sceKernelStat(path, sb)` / `sceKernelFstat(fd, sb)` (preenchendo `st_size`).
3. **Resolução de NIDs (`src/loader/nid_resolver.cpp`):**
   - Registrar os símbolos de `libkernel` correspondentes.
4. **Testes (`tests/test_runtime_av.cpp`):**
   - Testar abertura, leitura, `lseek`, `stat` e fechamento de arquivo virtual via `MemorySpace`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
