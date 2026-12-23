# Meta 63 — Chamadas e Saltos via Ponteiro de Vtable (`call [reg+disp]` e `jmp [reg+disp]`)

## Objetivo
Implementar a decodificação e emissão C++ para chamadas e saltos indiretos através de memória (`0xFF /2` `call qword ptr [reg+disp]` e `0xFF /4` `jmp qword ptr [reg+disp]`), essenciais para despacho de métodos virtuais em C++ (*vtables* usadas em motores de jogos PS4 como o do Limbo).

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `CallMemDisp` e `JmpMemDisp`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Estender o bloco Group 5 (`0xFF`) para `mod != 3` e `subop == 2` (`call`) / `4` (`jmp`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Ler o ponteiro de destino em `mem.read64(ctx.regs[dst] + static_cast<int64_t>(mem_disp))` e despachar via `SyncManager::instance().find_function(...)`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `call qword ptr [rax + 0x18]` e `jmp qword ptr [rdi + 0x20]`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
