# Meta 12 — Info: Decodificador de Shaders GCN/PSSL & Emissão SPIR-V

> Índice: [Metas](README.md) | Status: [12_META_STATUS](12_META_STATUS.md) | Docs: [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Implementar a base de decodificação de *shaders* binários **AMD GCN / PS4 PSSL** (extraídos de endereços apontados por `PM4_IT_SET_SH_REG` ou binários `.sb`) e gerar módulos **SPIR-V** iniciais compatíveis com Vulkan.

## Escopo Planejado
- Tipos `ShaderStage` e `ShaderHeaderInfo` em `include/runtime/types/`.
- Parser inicial de cabeçalho de *shader* PSSL/GCN e instruções escalares/vetoriais básicas (`s_endpgm`, `v_mov_b32`, `v_add_f32`, `exp`).
- Emissor mínimo de cabeçalho e módulo **SPIR-V** binário (`0x07230203`).
- Testes automatizados no `runtime_av_tests` validando parsing de *shader* GCN e geração de SPIR-V válido.
