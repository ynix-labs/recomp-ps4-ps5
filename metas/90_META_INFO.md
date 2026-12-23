# Meta 90 — Depuração e Leitura de PFS Externo `mode = 0x0d` em `.pkg` PS4 (`CUSA47783`)

## Objetivo
Investigar e corrigir a leitura do PFS externo criptografado (`mode = 0x0d`, `dinodeS32`) no `PfsImage` / `PfsCrypto` para extrair automaticamente o `eboot.bin` de pacotes `.pkg` reais de PS4 (como `games/examples/ps4/[SuperPSX]-Vampire.Survivors_CUSA47783_v1.00_[11.50]-PS4.pkg`), destravando a análise `--coverage` e testes reais no PS4 em paralelo com o PS5.

## Escopo
1. **Diagnóstico do `PfsImage::parse_impl` (`src/pkg/pfs_image.cpp`) & `PfsCrypto` (`src/pkg/pfs_crypto.cpp`)**:
   - Verificar layout de `dinodeS32` (assinado), número de setores XTS por bloco e derivação de chaves (`image_key.bin` / `ekpfs`) no `CUSA47783-PS4.pkg`.
2. **Extração & `--coverage` no `Vampire Survivors` PS4**:
   - Validar `ps4recomp --pkg-info` listando os arquivos do PFS e rodar `--inspect` / `--coverage` no `eboot.bin` de PS4.
3. **Testes & Documentação**:
   - Garantir `ctest` 5/5 aprovado e atualizar `docs/CROSSGEN_SMOKE_TEST.md` com os números reais do PS4 vs. PS5.
