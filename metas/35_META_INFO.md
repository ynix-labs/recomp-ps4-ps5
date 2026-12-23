# Meta 35 — Instruções Condicionais `cmovcc` e `setcc` x86-64 no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para movimentos condicionais (`0x0F 0x40..0x4F` `cmovcc r64, r64`) e atribuição condicional de byte (`0x0F 0x90..0x9F` `setcc r8`), comuns em código compilado pelo Clang do PS4 Orbis SDK para evitar ramificações (*branchless code*).

## Escopo Técnico
1. **Enums (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `CmovccRegReg` e `SetccReg` (armazenando o código de condição `cc = opcode & 0x0F` em `insn.imm` para tratamento uniforme).
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x40..0x4F` (com ModRM `11 reg rm`) e `0x0F 0x90..0x9F` (com ModRM `11 xxx rm`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Criar helper compartilhado `cond_expr(uint8_t cc)` mapeando `0x4` (`e/z`), `0x5` (`ne/nz`), `0xC` (`l`), `0xD` (`ge`), `0xE` (`le`), `0xF` (`g`), `0x2` (`b/c`), `0x3` (`ae/nc`), `0x6` (`be`), `0x7` (`a`), etc. sobre `ctx.zf`, `ctx.sf`, `ctx.cf`.
   - Emitir `if (<cond>) ctx.regs[dst] = ...;` para `CmovccRegReg` e `ctx.regs[dst] = (ctx.regs[dst] & ~0xFFULL) | (<cond> ? 1ULL : 0ULL);` para `SetccReg`.
4. **Testes (`tests/test_recomp.cpp`):**
   - Testar decodificação e emissão de `cmove`, `cmovne`, `sete`, `setl`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
