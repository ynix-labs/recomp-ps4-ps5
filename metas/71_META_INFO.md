# Meta 71 — `cmpxchg` (`0x0F 0xB1`) e `xchg` (`0x87`) em Memória `[base+disp]` no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão de `cmpxchg [base+disp], r` (`0x0F 0xB1` com e sem `LOCK 0xF0`) e `xchg [base+disp], r` (`0x87`), fundamentais para mutexes, spinlocks, `std::atomic::compare_exchange_*` e primitivas de sincronização em jogos de PS4/PS5.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `CmpxchgMemReg` e `XchgMemReg`.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Estender `0x0F 0xB1` (`cmpxchg`) e `0x87` (`xchg`) para operandos de memória `[base+disp]` (32-bit e 64-bit).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir `CmpxchgMemReg` e `XchgMemReg` atualizando memória, `ctx.rax()` e `ctx.zf`.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `lock cmpxchg [rdi+8], rdx` e `xchg [rsi+4], eax` via `ctest`.
