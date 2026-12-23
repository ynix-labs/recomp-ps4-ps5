# Meta 58 — Acesso de Memória 8-bit e 16-bit (`mov` / `movzx` / `movsx` `[base + disp]`)

## Objetivo
Implementar a decodificação e emissão C++ para leitura e escrita de 8 bits (`0x88` `mov [base+disp], r8`, `0x8A` `mov r8, [base+disp]`) e 16 bits (`0x66 0x89`/`0x8B`), além de `movzx r32, byte/word [base+disp]` (`0x0F 0xB6`/`0xB7`), fundamentais para manipulação de strings, flags booleanas, headers binários e tabelas de caracteres em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Utilizar `insn.is_64bit` / largura em `DecodedInsn` ou adicionar `MovByteMemReg`, `MovRegByteMem`, `MovzxRegMem`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x88`, `0x8A` e `0x0F 0xB6/0xB7` com operando de memória `[base + disp]`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir `mem.read_bytes(..., 1/2)` e `mem.write_bytes(..., 1/2)`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de leitura/escrita de 8 e 16 bits.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
