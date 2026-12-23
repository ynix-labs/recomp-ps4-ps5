# Meta 70 — Operações `xadd` (`0x0F 0xC1`), `bsf`/`bsr` em Memória e `movd` (`0x66 0x0F 0x6E/0x7E`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções `xadd r/m, r` (`0x0F 0xC1` — muito usada em contadores atômicos `std::atomic` / `shared_ptr` com `lock xadd`), além de suporte a `movd` 32-bit entre registrador GPR e `XMM` (`0x66 0x0F 0x6E` / `0x66 0x0F 0x7E` sem `REX.W`).

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `XaddRegReg` e `XaddMemReg` (ou reutilizar `is_64bit` + `mem_disp`).
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x0F 0xC1` (com e sem prefixo `LOCK 0xF0`) em registrador e `[base+disp]`.
   - Garantir distinção correta entre `movd` (32-bit, sem `REX.W`) e `movq` (64-bit, com `REX.W`) em `0x66 0x0F 0x6E` e `0x66 0x0F 0x7E`.
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir `xadd` com retorno do valor anterior e soma no destino, além de `movd` 32-bit.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `lock xadd [rdi+disp], eax` e `movd` via `ctest`.
