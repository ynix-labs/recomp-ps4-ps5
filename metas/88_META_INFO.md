# Meta 88 — Extensão `VEX` (AVX `vucomiss`/`vucomisd`, `vcvtsi2ss`/`sd`, `vcvttss2si`/`sd` e `[rip+disp32]`) no `X86Lifter`

## Objetivo
Elevar a cobertura de decodificação em binários PS5 (`PPSA21703/eboot.bin`, atualmente em `87,42%`) adicionando as instruções AVX mais frequentes restantes no bloco `VEX` (`0xC4`/`0xC5`):
- Comparações escalares AVX: `vucomiss` / `vucomisd` (`vop == 0x2E` / `0x2F`)
- Conversões AVX: `vcvtsi2ss` / `vcvtsi2sd` (`0x2A`), `vcvttss2si` / `vcvttsd2si` (`0x2C`), `vcvtss2sd` / `vcvtsd2ss` (`0x5A`), `vsqrtss` / `vsqrtsd` (`0x51`)
- Endereçamento `[rip+disp32]` (`mod == 0 && (rm & 7) == 5`) para carregamentos `vmovss`/`vmovsd`/`vmovaps`/`vaddss` de constantes em `.rodata`!

## Escopo
1. **`X86Lifter` (`src/lifter/x86_lifter.cpp`)**:
   - Decodificar `0x2A`, `0x2C`, `0x2E`, `0x2F`, `0x51`, `0x5A` dentro do bloco `VEX` (reg-reg e memória), além de `mod == 0 && (rm & 7) == 5` (`[rip+disp32]`).
2. **`CppEmitter` (`src/emitter/cpp_emitter.cpp`)**:
   - Reutilizar os casos existentes (`UcomissXmmXmm`, `Cvtsi2ssXmmReg`, `Cvttss2siRegXmm`, `SqrtssXmmXmm`, `Cvtss2sdXmmXmm`, `UcomiMem`, `Cvtsi2fpMem`, `SqrtScalarMem`) e adicionar `VexRipRelLoad` se necessário para `[rip+disp32]`.
3. **Testes & Cobertura**:
   - Validar via `ctest` e medir o novo percentual em `PPSA21703/eboot.bin`.
