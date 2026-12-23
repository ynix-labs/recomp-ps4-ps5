# Meta 39 — Divisão Inteira x86-64 (`div` e `idiv`) no Lifter

## Objetivo
Implementar a decodificação e emissão C++ para divisão inteira sem sinal (`0xF7 /6` `div r`) e com sinal (`0xF7 /7` `idiv r`), operando sobre `rdx:rax` (64 bits) ou `edx:eax` (32 bits) e armazenando quociente em `rax` e resto em `rdx`.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `DivReg` e `IdivReg`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Estender o bloco Group 3 (`0xF7`) para reconhecer `subop == 6` (`div`) e `subop == 7` (`idiv`).
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir divisão segura (`__uint128_t` / `__int128_t` em 64 bits ou `uint64_t` / `int64_t` em 32 bits, com guarda para divisor zero).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão de `div ecx`, `idiv rbx`.

## Critério de Conclusão
- Todos os testes (`pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests`) compilando e passando 100% via `ctest`.
