# Meta 59 — Largura Explícita 32-bit em Memória (`mov r32, [base+disp]` e `mov [base+disp], r32`)

## Objetivo
Garantir que acessos de memória de 32 bits (`0x8B`/`0x89` sem `REX.W` e sem `0x66`) leiam e escrevam exatamente **4 bytes** (com *zero-extension* para 64 bits em `mov r32, [mem]`) em vez de 8 bytes, evitando corrupção de campos adjacentes em estruturas C/C++ e leitura fora dos limites em jogos PS4.

## Escopo Técnico
1. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Em `0x89`/`0x8B` sem `REX.W` e sem `0x66` (`!rex_w && !pfx_66 && !has_index`), emitir `MovSizedRegMem` / `MovSizedMemReg` com `scale = 4`.
2. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Já suporta `sz = 4` em `MovSizedRegMem` e `MovSizedMemReg`.
3. **Testes (`tests/test_recomp.cpp`):**
   - Validar `mov eax, [rdi + 4]` (4 bytes) vs `mov rax, [rdi + 8]` (8 bytes) e `mov [rsi + 12], ecx` (4 bytes).

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
