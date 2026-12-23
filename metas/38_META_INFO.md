# Meta 38 — Operações Unárias e Extensão de Sinal x86-64 (`neg`, `not`, `inc`, `dec`, `cdq`/`cqo`)

## Objetivo
Implementar a decodificação e emissão C++ para instruções unárias e de extensão de sinal muito frequentes em código compilado pelo Clang/LLVM do PS4: `neg` (`0xF7 /3`), `not` (`0xF7 /2`), `inc`/`dec` (`0xFF /0`, `0xFF /1`) e `cdq`/`cqo` (`0x99`).

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `NegReg`, `NotReg`, `IncReg`, `DecReg`, `CdqCqo`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0xF7` com `mod == 3` e `subop == 2` (`not`) / `3` (`neg`), `0xFF` com `mod == 3` e `subop == 0` (`inc`) / `1` (`dec`), e `0x99` (`cdq` / `cqo` com `rex_w`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir operações sobre `ctx.regs[dst]` respeitando largura 32/64 bits e extensão de sinal `eax -> edx:eax` (`cdq`) ou `rax -> rdx:rax` (`cqo`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Testar decodificação e emissão de `neg`, `not`, `inc`, `dec`, `cdq` e `cqo`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
