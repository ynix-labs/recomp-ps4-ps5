# Meta 33 — Salto Indireto via Memória (`jmp qword ptr [rip + disp32]`) e GOT/PLT Thunks no Lifter

## Objetivo
Implementar suporte completo a `jmp qword ptr [rip + disp32]` (`0xFF /4` com `ModRM=0x25`) no `X86Lifter` e `CppEmitter`, permitindo que *thunks* PLT/GOT e *stubs* de importação do PS4 (`jmp [rip+disp32]`) sejam decodificados e emitidos como chamadas/despachos para o stub HLE resolvido pelo `NidResolver` ou despacho dinâmico via `SyncManager`.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `JmpRipRelMem` (`jmp [target_addr]`).
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Reconhecer `0xFF` com `reg == 4` e `modrm == 0x25` (`[rip + disp32]`), calculando `target_addr = rip + length + disp32`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir chamada direta ao stub HLE quando `target_addr` estiver no mapa de `call_targets` (ou `mem.read64(target_addr)` + `SyncManager::instance().find_function(...)` como fallback dinâmico), seguido de `return;`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação de `FF 25 <disp32>` e emissão para `call_targets` e fallback dinâmico.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
