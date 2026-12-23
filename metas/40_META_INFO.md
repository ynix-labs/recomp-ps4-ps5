# Meta 40 — Conversões SSE/SSE2 Inteiro ↔ Ponto Flutuante (`cvtsi2ss`, `cvtsi2sd`, `cvttss2si`, `cvttsd2si`)

## Objetivo
Implementar a decodificação e emissão C++ para conversões escalares entre registradores inteiros (`r32`/`r64`) e registradores SIMD (`xmm`), essenciais para física, áudio, câmera e UI em jogos PS4: `cvtsi2ss` (`F3 0F 2A`), `cvtsi2sd` (`F2 0F 2A`), `cvttss2si` (`F3 0F 2C`) e `cvttsd2si` (`F2 0F 2C`).

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `Cvtsi2ssXmmReg`, `Cvtsi2sdXmmReg`, `Cvttss2siRegXmm`, `Cvttsd2siRegXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x2A` (`pfx_f3` / `pfx_f2`) e `0x0F 0x2C` (`pfx_f3` / `pfx_f2`) com `mod == 3` e `rex_w`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir conversões diretas usando `ctx.xmm[...].f32[0]` / `.f64[0]` e `static_cast<int32_t>` / `static_cast<int64_t>`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão das 4 instruções.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
