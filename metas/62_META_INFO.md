# Meta 62 — `push [base+disp]` (`0xFF /6`) e `pop [base+disp]` (`0x8F /0`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para empilhamento e desempilhamento direto de valores em memória (`0xFF /6` `push qword ptr [base+disp]` e `0x8F /0` `pop qword ptr [base+disp]`), usados em salvamento de registradores/variáveis em *frames* otimizados e passagem de argumentos pela pilha.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `PushMem` e `PopMem`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0xFF /6` e `0x8F /0` com `mod = 0/1/2` (`[base + disp]`, incluindo `[rsp+disp]`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir `mem.push64(mem.read64(addr))` e `mem.write64(addr, mem.pop64(ctx))`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `push qword ptr [rdi+8]` e `pop qword ptr [rsp+0x10]`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
