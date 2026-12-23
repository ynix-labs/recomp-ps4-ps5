# Meta 86 — Expansão de NIDs Reais (PS4/PS5) e Descoberta de Funções por Símbolos/Relocações no Lifter

## Objetivo
Aproveitar os `664` símbolos e `58.118` relocações recém-extraídos pela Meta 85 no `eboot.bin` real (PS5 `PPSA21703` e PS4):
1. Mapear os principais NIDs reais (`libkernel`, `libc`, `libSceVideoOut`, `libScePad`, `libSceAudioOut`, `libSceAgc*`, `libSceSystemService`, `libSceUserService`, `libSceSaveData`) para elevar a resolução de `5/664` para cobertura ampla.
2. Expandir a descoberta de funções no `X86Lifter` / `ps4recomp` usando os endereços de símbolos exportados, entradas de `.init_array` / `DT_INIT` e alvos de relocações de código.

## Escopo
1. **`NidResolver` (`src/loader/nid_resolver.cpp`)**:
   - Registrar os NIDs reais mais frequentes observados no `eboot.bin` de *Vampire Survivors* (PS5) e títulos PS4.
2. **Descoberta de Funções (`src/lifter/x86_lifter.cpp` / `src/cli/main.cpp`)**:
   - Incluir endereços de símbolos de função (`STT_FUNC`) e ponteiros de código das relocações como sementes adicionais para `discover_functions`.
3. **Testes & Cobertura**:
   - Validar via `ctest` e medir o salto de resolução de NIDs e funções descobertas em `PPSA21703/eboot.bin`.
