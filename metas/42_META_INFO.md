# Meta 42 — Suporte a PFS Assinado/Criptografado (`dinodeS32` + EKPFS/AES-XTS) para Extração de `eboot.bin`

## Objetivo
Implementar a leitura de `dinodeS32` (PFS assinado, `mode & 0x01`) e descriptografia AES-128-XTS com derivação EKPFS (incluindo passcode padrão de fPKG `0000...0000`) no módulo `pkg`, permitindo extrair `pfs_image.dat` e o `eboot.bin` + assets internos de `games/examples/Limbo.pkg` para `games/build/standalone/Limbo/`.

## Escopo Técnico
1. **Criptografia PFS (`include/pkg/pfs_crypto.hpp` / `src/pkg/pfs_crypto.cpp`):**
   - Implementar AES-128 (ECB/CBC/XTS) e derivação de chaves EKPFS/Tweak/Data a partir do `content_id` e passcode.
2. **Parser `dinodeS32` (`src/pkg/pfs_image.cpp`):**
   - Suportar `mode & 0x01` (layout `dinodeS32` com hashes HMAC-SHA256 por bloco) e leitura da imagem interna `pfs_image.dat` montada em `PfsImage`.
3. **Extração Completa (`ps4recomp --pkg-extract`):**
   - Extrair `eboot.bin` e diretórios de jogo de `Limbo.pkg` para `games/build/standalone/Limbo/`.
4. **Testes (`tests/test_pkg.cpp`):**
   - Validar derivação de chave e decodificação AES-XTS + `dinodeS32` sintético, mantendo `ctest` 100%.

## Critério de Conclusão
- `pkg_tests`, `recomp_tests`, `runtime_av_tests`, `vfs_pak_tests`, `e2e_pipeline_tests` passando 100% via `ctest`, e `eboot.bin` do Limbo extraído/inspecionável.
