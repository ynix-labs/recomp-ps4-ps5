# Meta 43 — Suporte a `--passcode`, `image_key.bin` e Montagem de `pfs_image.dat` Interno

## Objetivo
Adicionar suporte a `--passcode <chave>` na CLI do `ps4recomp`, decodificação de `entry_keys.bin` / `image_key.bin` e montagem automática da imagem PFS interna (`pfs_image.dat`) após descriptografar o PFS externo, viabilizando a extração do `eboot.bin` de pacotes com passcode customizado ou `pfs_image.dat` aninhado como o `Limbo.pkg`.

## Escopo Técnico
1. **CLI (`src/cli/main.cpp`):**
   - Aceitar `--passcode <32_chars>` em `--pkg-info`, `--pkg-extract` e `--pkg-recomp`.
2. **Montagem de PFS Interno (`src/pkg/pfs_image.cpp`):**
   - Quando a imagem PFS externa contiver `pfs_image.dat` (ou `uroot`), abrir automaticamente a imagem PFS interna para listar e extrair `eboot.bin` e assets de jogo.
3. **Testes (`tests/test_pkg.cpp`):**
   - Testar cadeia completa de PFS externo AES-128-XTS contendo `pfs_image.dat` interno com `eboot.bin`.

## Critério de Conclusão
- Todos os testes (`5/5` suítes) passando 100% via `ctest`.
