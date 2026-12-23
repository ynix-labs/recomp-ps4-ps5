# Meta 55 — Aritmética e Lógica Vetorial Empacotada SSE (`addps`, `subps`, `mulps`, `divps`, `andps`, `orps`)

## Objetivo
Implementar a decodificação e emissão C++ para operações vetoriais de 4 floats simultâneos (`0F 58` `addps`, `0F 5C` `subps`, `0F 59` `mulps`, `0F 5E` `divps`, `0F 54` `andps`, `0F 56` `orps`), essenciais para matemática 3D/2D (vetores `vec4` e matrizes 4x4) em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `AddpsRegReg`, `SubpsRegReg`, `MulpsRegReg`, `DivpsRegReg`, `AndpsRegReg`, `OrpsRegReg`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x54/0x56/0x58/0x59/0x5C/0x5E` sem prefixos `F2`/`F3`/`66` com `mod == 3`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir loops `for (int i = 0; i < 4; ++i)` sobre `f32[i]` (para aritmética) e `u64[0..1]` (para `andps`/`orps`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão das 6 instruções.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
