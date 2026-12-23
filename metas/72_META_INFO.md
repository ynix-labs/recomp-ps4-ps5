# Meta 72 — `inc`/`dec` (`0xFF /0 /1`) e `not`/`neg` (`0xF7 /2 /3`) em Memória `[base+disp]` no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções unárias sobre memória `[base+disp]`: `inc` (`0xFF /0`), `dec` (`0xFF /1`), `not` (`0xF7 /2`) e `neg` (`0xF7 /3`) em 32-bit e 64-bit, muito comuns em contadores de referência, loops e manipulação de flags em memória.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `IncMem`, `DecMem`, `NotMem`, `NegMem`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0xFF /0 /1` e `0xF7 /2 /3` sobre `[base+disp]` (incluindo SIB `[rsp+disp]`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura-modificação-escrita tipada (`uint32_t` / `uint64_t`) e atualização de flags (`zf`, `sf`, `cf`).
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `inc`, `dec`, `not` e `neg` em memória via `ctest`.
