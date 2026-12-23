# Meta 03 — Info: SSE/AVX, Jump Tables & Expansão Orbis OS

> Índice: [Metas](README.md) | Status: [03_META_STATUS](03_META_STATUS.md) | Docs: [Lifter & Emissor](../docs/LIFTER_AND_EMITTER.md) • [Runtime Orbis OS HLE](../docs/ORBIS_RUNTIME.md)

## Objetivo
Preparar o *lifter* e o *runtime* para lidar com código compilado real de jogos comerciais do PS4, que fazem uso intenso de ponto flutuante SIMD (SSE/AVX), *switch/case* (*jump tables*) e dezenas de bibliotecas do Orbis OS.

## Escopo Planejado
- Adicionar registradores `XMM0..XMM15` ao `CpuContext` e instruções SSE/SSE2 básicas (`movaps`, `movss`, `addss`, `mulss`, etc.).
- Suporte a saltos indiretos (`jmp rax`, *jump tables* em `.rodata`).
- Carregamento automático de segmentos `PT_LOAD` para dentro da `MemorySpace` no início da execução nativa.
- Expansão do `NidResolver` e stubs HLE (`libSceSysmodule`, `libSceUserService`, `libSceNet`, `libc`).
