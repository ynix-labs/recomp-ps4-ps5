# Meta 37 — Sistema de SaveData Orbis OS (`libSceSaveData`)

## Objetivo
Implementar os stubs HLE de `libSceSaveData` (`sceSaveDataInitialize`, `sceSaveDataMount`, `sceSaveDataUmount`, `sceSaveDataDelete`) mapeando pontos de montagem `/savedata0` para um diretório local persistente, permitindo que jogos salvem e carreguem progresso usando `sceKernelOpen`/`Read`/`Write` ou APIs de arquivo padrão.

## Escopo Técnico
1. **Gerenciador de SaveData (`SaveDataManager` ou integração no `VfsDevice`):**
   - Criar diretório de save isolado por título/usuário e expor ponto de montagem `/savedata0`.
2. **Stubs HLE em `orbis_hle` (`include/runtime/orbis_hle.hpp` / `src/runtime/orbis_hle.cpp`):**
   - `sceSaveDataInitialize`, `sceSaveDataMount` (retornando ponto de montagem `/savedata0`), `sceSaveDataUmount`, `sceSaveDataDelete`.
3. **Resolução de NIDs (`src/loader/nid_resolver.cpp`):**
   - Registrar os símbolos de `libSceSaveData`.
4. **Testes (`tests/test_runtime_av.cpp`):**
   - Validar ciclo de inicialização, montagem `/savedata0`, desmontagem e remoção.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
