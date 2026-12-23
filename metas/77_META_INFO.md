# Meta 77 — Operações SSE2 Vetoriais de Dupla Precisão (`addpd`/`subpd`/`mulpd`/`divpd` e `movapd`/`movupd`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções vetoriais 128-bit de dupla precisão (`0x66 0x0F 0x58/0x5C/0x59/0x5E`, `0x66 0x0F 0x54/0x56/0x57` e `0x66 0x0F 0x10/0x11/0x28/0x29`) tanto registrador-para-registrador quanto com memória `[base+disp]`.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `Vec128DoubleReg` e `Vec128DoubleMem` (ou parametrizar `is_64bit` para `.f64[0..1]`).
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x66 0x0F 0x58/0x59/0x5C/0x5E` (`addpd`/`mulpd`/`subpd`/`divpd`), `0x66 0x0F 0x54/0x56/0x57` (`andpd`/`orpd`/`xorpd`) e `0x66 0x0F 0x10/0x11/0x28/0x29` (`movupd`/`movapd`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir loops de 2 elementos sobre `.f64[i]` e `.u64[i]`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `addpd`, `mulpd`, `xorpd` e `movapd` via `ctest`.
