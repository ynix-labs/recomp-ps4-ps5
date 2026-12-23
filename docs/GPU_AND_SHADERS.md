# GPU, PM4 & Shaders GCN → SPIR-V

> Índice: [Documentação](README.md) | Anterior: [Runtime Orbis OS HLE](ORBIS_RUNTIME.md)

Esta área é responsável por traduzir o pipeline gráfico do PlayStation 4 (GNM/GNMX, pacotes PM4 e *shaders* AMD GCN/PSSL) para uma camada compatível com **Vulkan / SPIR-V**.

## Componentes (`include/runtime/`)

1. **`Pm4Parser` ([pm4_parser.hpp](../include/runtime/pm4_parser.hpp))**:
   - Decodifica *command buffers* PM4 Type-0 e Type-3 submetidos via `sceGnmSubmitCommandBuffers`.
   - Opcodes principais: `PM4_IT_NOP`, `PM4_IT_SET_CONTEXT_REG`, `PM4_IT_DRAW_INDEX_2`, `PM4_IT_DRAW_INDEX_AUTO` e `PM4_IT_EVENT_WRITE_EOP`.
2. **`VideoOutDevice` & `GpuContextState` ([gpu_backend.hpp](../include/runtime/gpu_backend.hpp))**:
   - Gerencia *handles* de vídeo (`sceVideoOutOpen`, `sceVideoOutRegisterBuffers`, `sceVideoOutSubmitFlip`).
   - Mantém o estado dos registradores de contexto da GPU (`GpuContextState`) atualizado por pacotes `SET_CONTEXT_REG`.
3. **`GcnShaderDecoder` ([gcn_shader.hpp](../include/runtime/gcn_shader.hpp))**:
   - Analisa cabeçalhos PSSL (`.sb`, assinatura `OrbShdr`) e decodifica instruções GCN (`s_nop`, `s_endpgm`, `v_mov_b32`, `v_add_f32`, `v_mul_f32`, `exp`).
4. **`SpirvEmitter` ([spirv_emitter.hpp](../include/runtime/spirv_emitter.hpp))**:
   - Emite módulos binários **SPIR-V 1.5** (`0x07230203`) com tipos (`OpTypeFloat`, `OpTypeVector`) e tradução de operações vetoriais (`OpFAdd`, `OpFMul`).

---
Relacionado: [Meta 04](../metas/04_META_INFO.md) • [Meta 11](../metas/11_META_INFO.md) • [Meta 12](../metas/12_META_INFO.md) • [Meta 16](../metas/16_META_INFO.md)
