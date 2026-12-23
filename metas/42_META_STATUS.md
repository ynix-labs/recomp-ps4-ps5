# Status — Meta 42

## Estado: Concluída (100%)

## Checklist
- [x] Implementar `PfsCrypto` (SHA-256, HMAC-SHA256, derivação EKPFS, AES-128-XTS por setor `0x1000`) em `include/pkg/pfs_crypto.hpp` e `src/pkg/pfs_crypto.cpp`.
- [x] Suportar `dinodeS32` (`mode & 0x01`) e detecção padrão/`newCrypt` em `PfsImage::open_from_file`.
- [x] Adicionar testes de `PfsCrypto` em `tests/test_pkg.cpp` e validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/` (próximo passo: Meta 43 com suporte a `--passcode` / `pfs_image.dat` interno para `Limbo.pkg`).
