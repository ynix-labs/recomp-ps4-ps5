# Meta 60 — ALU e Comparação com Operando de Memória (`add`/`sub`/`cmp` `r, [base+disp]` e `[base+disp], imm`)

## Objetivo
Implementar a decodificação e emissão C++ para instruções ALU/CMP que operam diretamente sobre memória (`0x03` `add r, [mem]`, `0x2B` `sub r, [mem]`, `0x3B` `cmp r, [mem]`, e `0x83 /0 /4 /7` `[mem], imm8`), reduzindo drasticamente instruções desconhecidas em código compilado de jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `AddRegMem`, `SubRegMem`, `CmpRegMem` e `CmpMemImm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x03`, `0x2B`, `0x3B` e `0x83` com `mod = 0/1/2` (`[base + disp]`) e largura 32/64 bits (`rex_w`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir leitura de 4/8 bytes de `MemorySpace` e atualização de registrador/flags (`zf`, `sf`, `cf`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `add rax, [rdi+8]`, `sub ecx, [rsi+4]`, `cmp rax, [rbp-8]` e `cmp dword ptr [rdi], 0`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
