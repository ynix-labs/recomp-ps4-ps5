# Meta 82 — Tabela de Stubs / NIDs Separada por SDK (`Orbis` vs. `Prospero`)

## Objetivo
Separar e organizar a resolução de NIDs e o registro de stubs HLE por perfil de SDK (`Orbis` PS4 vs. `Prospero` PS5) no `NidResolver` e no `ModuleManager` / `OrbisHle`, evitando colisões de símbolos ou bibliotecas entre os dois consoles e preparando o terreno para o *Smoke Test Cross-Gen* (Meta 83).

## Escopo
1. **Enum `SdkProfile` (`include/loader/enums/sdk_profile.hpp`)**:
   - `Common`, `OrbisPS4`, `ProsperoPS5`.
2. **Separação no `NidResolver` (`include/loader/nid_resolver.hpp` / `src/loader/nid_resolver.cpp`)**:
   - Suportar lookup filtrado/priorizado por `SdkProfile` (`resolve(nid, profile)` mantendo compatibilidade com `resolve(nid)`).
   - Registrar NIDs e nomes de stubs específicos de PS5 (`libSceAgc`, `libSceAgcDriver`, `sceAgcInit`, `sceAgcDriverSubmitCommandBuffers`, etc.) no perfil `ProsperoPS5`.
3. **Stubs HLE no Runtime (`src/runtime/orbis_hle.cpp`)**:
   - Implementar stubs HLE correspondentes para as chamadas `libSceAgc` conectando ao `VideoOutDevice::submit_agc_commands`.
4. **Testes (`tests/test_recomp.cpp` / `tests/test_runtime_av.cpp`)**:
   - Validar isolamento de perfil `OrbisPS4` vs `ProsperoPS5` e despacho HLE via `ctest`.
