# Status — Meta 43

## Estado: Parcial (reaberta pela análise do Limbo)

## Checklist
- [x] Adicionar opção `--passcode <32_chars>` na CLI (`ps4recomp --pkg-info` e `--pkg-extract`) e em `PkgArchive::open_pfs`.
- [x] Implementar `PfsImage::open_from_bytes` e montagem automática de `pfs_image.dat` interno em `PfsImage`.
- [x] Adicionar teste sintético de PFS externo criptografado (AES-128-XTS) com PFS interno em `tests/test_pkg.cpp`.
- [x] Validar os testes sintéticos existentes.
- [ ] Implementar e testar a leitura/descriptografia de `entry_keys.bin` e `image_key.bin`; isso aparece no objetivo original, mas não foi implementado.
- [ ] Validar a extração real de `eboot.bin` do Limbo. O passcode de 32 zeros foi testado e falhou.

## Correção encontrada na análise do Limbo

O teste sintético comprova a derivação quando a passcode já é conhecida; ele não comprova a recuperação da passcode nem a abertura de PKGs reais protegidos. `PkgArchive::read_entry()` retorna dados crus, e `PkgArchive::open_pfs()` não consulta `entry_keys.bin` nem `image_key.bin`. Por isso, a meta não atende ao objetivo completo descrito em `43_META_INFO.md`.
