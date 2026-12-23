# Status — Meta 43

## Estado: Concluída (100%)

## Checklist
- [x] Adicionar opção `--passcode <32_chars>` na CLI (`ps4recomp --pkg-info` e `--pkg-extract`) e em `PkgArchive::open_pfs`.
- [x] Implementar `PfsImage::open_from_bytes` e montagem automática de `pfs_image.dat` interno em `PfsImage`.
- [x] Adicionar teste E2E de PFS externo criptografado (AES-128-XTS) + `pfs_image.dat` interno em `tests/test_pkg.cpp`.
- [x] Validar via `ctest` (`5/5` suítes aprovadas) e atualizar documentação em `docs/` e `metas/`.
