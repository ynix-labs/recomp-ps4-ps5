# Meta 61 — Escrita Imediata em Memória (`mov [base+disp], imm32` `0xC7 /0`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para inicialização direta de campos em memória com imediatos de 32 bits (`0xC7 /0` `mov dword/qword ptr [base+disp], imm32`), extremamente comum em inicialização de *structs* Orbis OS (`SceVideoOut`, `SceSaveData`, `ScePad`), variáveis locais na pilha e zeramento de ponteiros.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `MovMemImm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0xC7 /0` com `mod = 0/1/2` (`[base + disp]`, incluindo `[rsp+disp]`) e `imm32` (4 bytes sem `REX.W`, 8 bytes com `REX.W` com extensão de sinal).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir `mem.write_bytes(ctx.regs[dst] + static_cast<int64_t>(mem_disp), &val, bytes)`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar `mov dword ptr [rdi + 4], 0x1234` e `mov qword ptr [rsp + 0x10], -1`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
