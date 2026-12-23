# Meta 78 — Operações SSE2 Inteiras Empacotadas (`paddd`/`psubd`/`paddq`/`psubq`/`pand`/`por`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções inteiras empacotadas SSE2 (`0x66 0x0F 0xFE` `paddd`, `0x66 0x0F 0xFA` `psubd`, `0x66 0x0F 0xD4` `paddq`, `0x66 0x0F 0xFB` `psubq`, `0x66 0x0F 0xDB` `pand`, `0x66 0x0F 0xEB` `por`) em registrador-para-registrador e com memória `[base+disp]`.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `Vec128IntReg` e `Vec128IntMem`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x66 0x0F 0xD4/0xDB/0xEB/0xFA/0xFB/0xFE` (reg-reg e `[base+disp]`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir loops sobre `.u32[0..3]` / `.u64[0..1]` conforme a instrução.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `paddd`, `psubd`, `paddq`, `pand` e `por` via `ctest`.
