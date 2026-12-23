# Meta 80 — Entrada por Diretório no VFS + Parser `param.json` (PS5)

## Objetivo
Permitir que o recompilador e o VFS operem diretamente sobre um diretório de jogo já extraído (como a pasta do PS5 `PPSA21703` em `games/examples/ps5/`), sem exigir um arquivo `.pkg`, além de implementar um parser nativo para `sce_sys/param.json` (equivalente PS5 ao `param.sfo` do PS4).

## Escopo
1. **Parser `ParamJsonDocument` (`include/pkg/param_json_parser.hpp` / `src/pkg/param_json_parser.cpp`)**:
   - Ler `titleId`, `contentId`, `contentVersion`, `localizedParameters` (`titleName`), `requiredSystemSoftwareVersion`, etc., de arquivos `param.json` do PS5 sem dependências externas pesadas.
2. **Entrada por Diretório no VFS & CLI (`--dir-info` / `--dir-recomp` / `VfsDevice`)**:
   - Montar `/app0/` diretamente sobre um diretório físico de jogo extraído, detectando automaticamente `eboot.bin` e `sce_sys/param.json` (PS5) ou `param.sfo` (PS4).
3. **Testes (`tests/test_pkg.cpp` / `tests/test_vfs_pak.cpp`)**:
   - Validar parsing de `param.json` e montagem direta de diretório no VFS via `ctest`.
4. **Documentação (`docs/`)**:
   - Documentar o fluxo de entrada por diretório e metadados `param.json` em PT-BR.
