# Meta 36 — Endereçamento SIB `[base + index*scale + disp]` no Lifter

## Objetivo
Implementar a decodificação e emissão C++ de acessos de memória com byte **SIB** (*Scale-Index-Base*, `mov r64, [base + index*scale + disp]` e `mov [base + index*scale + disp], r64`, além de `lea r64, [base + index*scale + disp]`), essenciais para indexação de arrays, tabelas de ponteiros e estruturas em binários PS4.

## Escopo Técnico
1. **Struct `DecodedInsn` (`include/lifter/types/decoded_insn.hpp`) e `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `index_reg` e `scale` (1, 2, 4, 8) em `DecodedInsn`, e `OpKind::MovRegMemSib`, `OpKind::MovMemSibReg`, `OpKind::LeaRegSib`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x8B`, `0x89` e `0x8D` quando `rm == 4` e `mod != 3` (presença de byte SIB), extraindo `scale`, `index` (com `REX.X`) e `base` (com `REX.B`), além de `disp8`/`disp32`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir o cálculo de endereço efetivo `base + index * scale + disp` com leitura/escrita em `MemorySpace` (ou atribuição direta no caso de `lea`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Testar `mov rax, [rdi + rsi*4 + 0x10]`, `mov [rdi + rcx*8], rax` e `lea rdx, [rax + rbx*2 + 4]`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
