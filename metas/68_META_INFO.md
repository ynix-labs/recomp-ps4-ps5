# Meta 68 — Operações ALU/TEST em Memória `[base+disp], imm` (`0x81`/`0x83`, `0xF7 /0`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das operações `add`, `or`, `and`, `sub`, `xor` sobre memória (`[base+disp], imm8/32` via `0x81`/`0x83`) e `test` sobre registrador e memória (`0xF7 /0`), muito comuns em flags de estado, contadores e estruturas de objetos C++ em jogos de PS4.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `AluMemImm` e `TestRegImm` / `TestMemImm`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender `0x81`/`0x83` para operandos de memória `[base+disp]` (`/0` add, `/1` or, `/4` and, `/5` sub, `/6` xor, `/7` cmp já existente).
   - Decodificar `0xF7 /0` (`test r/m, imm32`) tanto em registrador quanto em `[base+disp]`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura-modificação-escrita atômica/tipada para `AluMemImm` e atualização de flags (`zf`, `sf`, `cf`) para `TestRegImm`/`TestMemImm`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar todas as variantes via `ctest`.
