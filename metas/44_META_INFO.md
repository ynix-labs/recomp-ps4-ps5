# Meta 44 — Backend de Janela Nativa Win32 + Vulkan Swapchain no `GpuBackend`

## Objetivo
Adicionar suporte opcional de janela nativa Win32 (`CreateWindowExW` + `VK_KHR_win32_surface` / `VkSwapchainKHR`) ao `GpuBackend` para que jogos recompilados possam apresentar frames reais em janela no Windows quando executados fora do modo *headless* de testes.

## Escopo Técnico
1. **Janela Win32 & Apresentação (`include/runtime/gpu_backend.hpp` / `src/runtime/gpu_backend.cpp`):**
   - Adicionar `bool enable_window_mode(uint32_t width, uint32_t height, const std::string& title)` e `pump_events()` (processando `PeekMessageW`/`DispatchMessageW` para manter a janela responsiva), mantendo o modo *headless* padrão para `ctest`.
2. **Integração `sceVideoOutSubmitFlip`:**
   - Ao executar `submit_flip`, processar eventos da janela quando ativa e registrar estatísticas de frame em `GnmFrameStats`.
3. **Testes (`tests/test_runtime_av.cpp`):**
   - Validar ciclo de vida `GpuBackend` em modo *headless* e verificação de API de eventos/apresentação sem travar os testes automatizados.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
