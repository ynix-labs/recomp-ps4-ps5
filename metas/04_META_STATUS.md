# Meta 04 — Status: Backend Gráfico Vulkan (GNM/GNMX) & Input/Áudio

> Info: [04_META_INFO](04_META_INFO.md) | Próxima Meta: [05_META_INFO](05_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Detecção opcional de Vulkan SDK no `CMakeLists.txt` (`PS4_HAS_VULKAN`) com fallback multiplataforma sem dependências externas obrigatórias.
- [x] `VideoOutDevice` implementado com gerenciamento de *handles*, `sceVideoOutOpen`, `sceVideoOutRegisterBuffers` e `sceVideoOutSubmitFlip`.
- [x] `Pm4Parser` implementado para decodificar pacotes PM4 Type-0 e Type-3 (`IT_SET_CONTEXT_REG`, `IT_DRAW_INDEX_2`, `IT_DRAW_INDEX_AUTO`, `IT_EVENT_WRITE_EOP`) em `sceGnmSubmitCommandBuffers`.
- [x] Entrada (`libScePad`: `scePadInit`, `scePadOpen`, `scePadReadState`) e Áudio (`libSceAudioOut`: `sceAudioOutOpen`, `sceAudioOutOutput`, `sceAudioOutClose`) implementados com NIDs registrados.
- [x] Suíte `runtime_av_tests` criada e passando 100% no `ctest`.
