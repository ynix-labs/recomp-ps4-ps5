# Meta 03 — Status: SSE/AVX, Jump Tables & Expansão Orbis OS

> Info: [03_META_INFO](03_META_INFO.md) | Próxima Meta: [04_META_INFO](04_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Estender `CpuContext` com registradores XMM/YMM (128/256 bits).
- [ ] Implementar decodificação de prefixos `0x66` / `0xF2` / `0xF3` para instruções SSE.
- [ ] Implementar detecção de *jump tables* no `X86Lifter`.
- [ ] Mapear segmentos `PT_LOAD` do `Ps4Binary` diretamente na inicialização do `recompiled_main.cpp`.
- [ ] Ampliar catálogo de NIDs e stubs HLE do Orbis OS.
