# Meta 69 — Operações 8-bit em Registrador e Memória (`0x80`, `0xF6 /0`, `0xC6 /0`) no Lifter

## Objetivo
Implementar no `X86Lifter` e no `CppEmitter` a decodificação e emissão das instruções de 8 bits mais frequentes em código C/C++ compilado:
- `mov byte ptr [base+disp], imm8` (`0xC6 /0`)
- `test r/m8, imm8` (`0xF6 /0` em registrador e memória `[base+disp]`)
- `cmp` / `add` / `or` / `and` / `sub` / `xor byte ptr [base+disp], imm8` e `cmp r8, imm8` (`0x80`)

> **Nota sobre o `Limbo.pkg`:** A auditoria inicial com `ps4recomp --pkg-info` validou o cabeçalho e o superblock PFS (`0x300000`), porém a partição PFS está criptografada com chave retail/custom (`PFS Files: 0` com passcode padrão), aguardando fPKG com passcode conhecido ou dump descriptografado para retomar a build standalone.

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Reutilizar `MovMemImm`, `CmpMemImm`, `AluMemImm`, `TestRegImm`, `TestMemImm` com `scale = 1` (ou `mem_width = 1`) e adicionar `CmpRegImm8` / `TestRegImm8` se necessário para preservar largura de 8 bits sem alterar o comportamento 32/64-bit existente.
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0xC6 /0` (`MovMemImm` de 1 byte).
   - Decodificar `0xF6 /0` (`TestRegImm` / `TestMemImm` de 1 byte).
   - Decodificar `0x80` (`CmpMemImm` / `AluMemImm` / `CmpRegImm8` de 1 byte).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir leitura/escrita de 1 byte (`uint8_t` / `int8_t`) preservando semântica de flags (`zf`, `sf`, `cf`).
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar todas as variantes 8-bit via `ctest`.
