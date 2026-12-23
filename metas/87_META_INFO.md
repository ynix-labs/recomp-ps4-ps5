# Meta 87 — Suporte Inicial a Prefixos `VEX` (AVX/AVX2 `0xC4` / `0xC5`) no `X86Lifter`

## Objetivo
Binários compilados para **PS5 (Prospero OS / Zen 2)** utilizam instruções **AVX/AVX2** codificadas com prefixos `VEX` de 2 bytes (`0xC5`) e 3 bytes (`0xC4`), reduzindo o índice de decodificação em `PPSA21703/eboot.bin`. Esta meta adiciona o decodificador base de prefixos `VEX` no `X86Lifter` e emite o equivalente escalar/vetorial SSE2/AVX no `CppEmitter` para as instruções mais frequentes (`vmovaps`/`vmovups`/`vxorps`/`vpxor`/`vaddss`/`vsubss`/`vmulss`/`vdivss`/`vaddsd`/`vsubsd`/`vmulsd`/`vdivsd`/`vzeroupper`).

## Escopo
1. **`OpKind` (`include/lifter/enums/op_kind.hpp`)**:
   - Adicionar `VexZeroUpper` e `VexScalarFloat3Op` (3 operandos `dst = src1 op src2`) ou reutilizar variantes existentes quando 2 operandos equivalerem (`vmovaps`, `vxorps`, `vpxor`).
2. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `VEX` 2-byte (`0xC5`) e 3-byte (`0xC4`), extraindo `R`, `X`, `B`, `W`, `mmmmm`, `vvvv`, `L` e `pp`.
   - Suportar `vzeroupper` (`0xC5 0xF8 0x77`), `vmovaps`/`vmovups`/`vmovdqa`/`vmovdqu`, `vxorps`/`vpxor`, e aritmética escalar 3-operandos (`vaddss`/`vsubss`/`vmulss`/`vdivss`/`vaddsd`/`vsubsd`/`vmulsd`/`vdivsd`).
3. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Emitir `VexScalarFloat3Op` e `VexZeroUpper` em C++20.
4. **Testes (`tests/test_recomp.cpp`)**:
   - Validar decodificação e emissão `VEX` via `ctest` e medir ganho de cobertura em `PPSA21703/eboot.bin`.
