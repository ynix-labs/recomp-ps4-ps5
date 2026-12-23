# Meta 52 — Conversões `float` ↔ `double` e Raiz Quadrada SSE/SSE2 (`cvtss2sd`, `cvtsd2ss`, `sqrtss`, `sqrtsd`)

## Objetivo
Implementar a decodificação e emissão C++ para conversões entre precisão simples e dupla (`F3 0F 5A` `cvtss2sd`, `F2 0F 5A` `cvtsd2ss`) e raiz quadrada escalar (`F3 0F 51` `sqrtss`, `F2 0F 51` `sqrtsd`), comuns em cálculos de distância, vetores e matrizes em jogos PS4.

## Escopo Técnico
1. **Enum `OpKind` (`include/lifter/enums/op_kind.hpp`):**
   - Adicionar `Cvtss2sdXmmXmm`, `Cvtsd2ssXmmXmm`, `SqrtssXmmXmm` e `SqrtsdXmmXmm`.
2. **Decodificador (`src/lifter/x86_lifter.cpp`):**
   - Decodificar `0x0F 0x5A` e `0x0F 0x51` com prefixos `0xF3` e `0xF2`.
3. **Emissor C++ (`src/emitter/cpp_emitter.cpp`):**
   - Emitir conversões `static_cast<double>(...)` / `static_cast<float>(...)` e `std::sqrt(...)` (`<cmath>`).
4. **Testes (`tests/test_recomp.cpp`):**
   - Validar decodificação e emissão das 4 instruções.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) compilando e passando 100% via `ctest`.
