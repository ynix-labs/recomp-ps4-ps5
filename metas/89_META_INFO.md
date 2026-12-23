# Meta 89 — Suporte Completo a Endereçamento `SIB` (`[base + index*scale + disp]`) em `ALU`/`CMP`/`VEX` no `X86Lifter`

## Objetivo
Atualmente o decodificador `SIB` completo (`[base + index*scale + disp]`) está ativo apenas em `mov` e `lea`, enquanto `add`/`sub`/`cmp` (`0x03`, `0x2B`, `0x3B`), `test`/`cmp` (`0x80`/`0x81`/`0x83`) e instruções `VEX`/`SSE2` de memória assumem apenas `base` quando `rm == 4`. Esta meta unifica a decodificação `SIB` completa para elevar ainda mais a precisão e cobertura em binários PS4/PS5.

## Escopo
1. **Helper `parse_mem_operand` no `X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Extrair um helper único para decodificar `ModRM` + `SIB` (`base`, `index`, `scale`, `disp`) e `RIP-rel`, evitando duplicação entre instruções.
2. **Emissão `SIB` (`src/emitter/cpp_emitter.cpp`)**:
   - Garantir que `index_reg != 4` seja somado com `scale` (`* 1/2/4/8`) quando presente nas operações de memória.
3. **Testes (`tests/test_recomp.cpp`)**:
   - Validar `add rax, [rdi + rsi*4 + 8]`, `cmp dword ptr [rbx + rcx*8], 0` e `vmovss xmm0, [rax + rdx*4 + 16]` via `ctest`.
