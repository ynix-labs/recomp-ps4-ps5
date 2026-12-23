# Meta 16 — Info: Tradução Real de Instruções GCN → SPIR-V (Shader Pipeline)

> Índice: [Metas](README.md) | Status: [16_META_STATUS](16_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Evoluir o `SpirvEmitter` para traduzir instruções reais decodificadas pelo `GcnShaderDecoder` (`v_mov_b32`, `v_add_f32`, `v_mul_f32`, `exp`) em operações SPIR-V (`OpTypeFloat`, `OpTypeVector`, `OpFAdd`, `OpFMul`, `OpStore` em saída de cor), além de separar classes compostas restantes (`PakWriter` / `Pm4Parser`) conforme o padrão do `AGENT.md`.

## Escopo Planejado
- Emissão de tipos vetoriais (`vec4`) e variáveis de saída em `SpirvEmitter`.
- Tradução de `V_MovB32`, `V_AddF32` e `V_MulF32` para opcodes SPIR-V.
- Testes unitários validando a geração de opcodes aritméticos SPIR-V no `runtime_av_tests`.
