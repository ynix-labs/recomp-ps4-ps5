# Status — Meta 41

## Estado: Concluída (100%)

## Checklist
- [x] Extrair `games/examples/Limbo.pkg` (`UP2054-CUSA01664_00-PLAYDEADD11LIMBO`, `LIMBO`, `CUSA01664`, `v01.00`) para `games/build/standalone/Limbo/` (25 entradas PKG extraídas).
- [x] Corrigir `PFS_MAGIC` (`20130315` decimal / `0x01332A0B`) em `pfs_image.hpp` e leitura de `pfs_image_offset`/`pfs_image_size` (`0x410`) em `PkgArchive`.
- [x] Diagnosticar superbloco PFS real (`offset=0x300000`, `size=0x8C30000`, `mode=0xD` assinado/criptografado com `dinodeS32`), definindo a Meta 42 para descriptografia EKPFS/AES-XTS e extração do `eboot.bin`.
- [x] Validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.
