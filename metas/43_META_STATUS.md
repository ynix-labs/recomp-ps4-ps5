# Status — Meta 43

## Estado: Parcial (reaberta pela análise do Limbo)

## Checklist
- [x] Adicionar opção `--passcode <32_chars>` na CLI (`ps4recomp --pkg-info` e `--pkg-extract`) e em `PkgArchive::open_pfs`.
- [x] Implementar `PfsImage::open_from_bytes` e montagem automática de `pfs_image.dat` interno em `PfsImage`.
- [x] Adicionar teste sintético de PFS externo criptografado (AES-128-XTS) com PFS interno em `tests/test_pkg.cpp`.
- [x] Validar os testes sintéticos existentes.
- [ ] Implementar e testar a leitura/descriptografia de `entry_keys.bin` e `image_key.bin`; isso aparece no objetivo original, mas não foi implementado.
- [ ] Validar a extração real de `eboot.bin` do Limbo. A passcode de 32 zeros deriva um DK1 que confere com `entry_keys.bin`, mas o PFS ainda não monta; o problema segue no caminho de descriptografia/interpretação do PFS.

## Correção encontrada na análise do Limbo

O teste sintético comprova a derivação quando a passcode já é conhecida. No PKG do Limbo, o digest do DK1 derivado da passcode de 32 zeros confere com `entry_keys.bin`, mas `PkgArchive::open_pfs()` ainda não monta o PFS. `read_entry()` continua retornando bytes crus, e a falha atual está sendo investigada na Meta 261.
