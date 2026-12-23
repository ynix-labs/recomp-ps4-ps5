# Meta 04 — Info: Backend Gráfico Vulkan (GNM/GNMX) & Input/Áudio

> Índice: [Metas](README.md) | Status: [04_META_STATUS](04_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Dar saída visual, áudio e controle reais para executáveis recompilados, traduzindo comandos da GPU do PS4 (**GNM/GNMX**) para **Vulkan** e integrando janela/controles via **SDL3/SDL2**.

## Escopo Planejado
- Integração de janela nativa e *swapchain* Vulkan via `sceVideoOutOpen` / `sceVideoOutSubmitFlip`.
- Decodificador básico de *command buffers* PM4 (GNM) para chamadas Vulkan.
- Mapeamento de controles PC/DualSense/Xbox para `libScePad` (`scePadReadState`).
- Saída de áudio para `libSceAudioOut`.
