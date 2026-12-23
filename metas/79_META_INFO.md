# Meta 79 — Deslocamentos e Comparações SSE2 Empacotadas (`pslld`/`psrld`/`psllq`/`psrlq`/`pcmpeqd`/`pcmpgtd`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções inteiras empacotadas SSE2 de deslocamento por imediato (`0x66 0x0F 0x72 /2 /4 /6` `psrld`/`psrad`/`pslld` e `0x66 0x0F 0x73 /2 /6` `psrlq`/`psllq`) e comparação vetorial (`0x66 0x0F 0x76` `pcmpeqd` e `0x66 0x0F 0x66` `pcmpgtd`), comuns em código otimizado para PS4 e PS5.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `Vec128ShiftImm` e `Vec128CmpReg`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x66 0x0F 0x72/0x73` (deslocamentos por `imm8`) e `0x66 0x0F 0x76/0x66` (`pcmpeqd`/`pcmpgtd`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir deslocamentos e comparações vetoriais gerando máscaras `0xFFFFFFFFu` / `0`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar todas as variantes via `ctest`.
