# Meta 81 — Abstração de Backend Gráfico (`GNM` vs. `AGC`)

## Objetivo
Isolar o `GpuBackend` atual em uma interface intermediária (`IGraphicsCommandTranslator` / `GraphicsDriverKind`) para que tanto o tradutor de comandos/shaders do **PS4** (`GCN` / `PM4` / `GNM`) quanto o do **PS5** (`RDNA 2` / `AGC`) alimentem o mesmo pipeline unificado Vulkan / SPIR-V sem acoplamento direto com um único console.

## Escopo
1. **Enum `GraphicsApiKind` (`include/runtime/enums/graphics_api_kind.hpp`)**:
   - `Unknown`, `OrbisGnm`, `ProsperoAgc`.
2. **Interface & Descritor (`include/runtime/graphics_command_bridge.hpp` / `src/runtime/graphics_command_bridge.cpp`)**:
   - Abstrair submissão de command buffers (`submit_command_buffer`), registro de shaders e flip de vídeo (`submit_frame`), roteando comandos `PM4` (PS4) ou `AGC` (PS5) para o `GpuBackend`.
3. **Integração no `GpuBackend` (`include/runtime/gpu_backend.hpp` / `src/runtime/gpu_backend.cpp`)**:
   - Expor seleção de modo gráfico (`OrbisGnm` / `ProsperoAgc`) e contadores de submissão por API.
4. **Testes (`tests/test_runtime_av.cpp`)**:
   - Validar tradução/submissão unificada tanto via fluxo `OrbisGnm` quanto `ProsperoAgc` via `ctest`.
