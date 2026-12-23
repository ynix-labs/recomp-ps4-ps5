# Meta 01 — Status: Fundação Modular, PKG/SFO & Loader ELF64

> Info: [01_META_INFO](01_META_INFO.md) | Próxima Meta: [02_META_INFO](02_META_INFO.md)

## Estado: Concluída (100%)

### Entregas Realizadas
- [x] Build CMake configurado com targets separados (`pkg_archive`, `orbis_runtime`, `recomp_core`, `ps4recomp`).
- [x] `PkgArchive` implementado com suporte a `--pkg-info` e `--pkg-extract`.
- [x] `SfoDocument` implementado lendo `TITLE`, `TITLE_ID` e `APP_VER`.
- [x] `BinaryLoader` validado com cabeçalhos PS4 (`ET_SCE_EXEC`, `PT_LOAD`, `PT_SCE_RELRO`) e detecção de `SELF`.
- [x] `NidResolver` funcional com suporte ao formato `<NID>#<Module>#<Library>`.
- [x] Testes `pkg_tests` e `recomp_tests` passando via `ctest`.
