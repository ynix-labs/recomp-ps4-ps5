# Meta 76 — Operações SSE2 Vetoriais (`addps`/`subps`/`mulps`/`divps`/`minps`/`maxps` e `andps`/`orps`/`xorps`) com Memória `[base+disp]` no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções vetoriais 128-bit SSE (`addps`, `subps`, `mulps`, `divps`, `minps`, `maxps`, `andps`, `orps`, `xorps`, além de `pxor` `0x66 0x0F 0xEF`) operando sobre `[base+disp]` de 16 bytes em memória, essenciais para matemática de matrizes/vetores 4D e renderização em jogos PS4/PS5.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `Vec128FloatMem` e `Vec128BitwiseMem`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender o bloco SSE/SSE2 de memória (`0x54`, `0x56`, `0x57`, `0x58`, `0x59`, `0x5C`, `0x5D`, `0x5E`, `0x5F` sem prefixos `F2`/`F3`/`66`, e `0xEF` com `66`) para `[base+disp]`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura de 16 bytes de memória e operação vetorial sobre os 4 `float`s (`.f32[0..3]`) ou 2 `uint64_t`s (`.u64[0..1]`).
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `addps`, `mulps`, `xorps` e `pxor` com `[base+disp]` via `ctest`.
