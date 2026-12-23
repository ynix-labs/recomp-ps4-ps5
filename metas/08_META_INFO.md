# Meta 08 — Info: Pipeline Unificado de Empacotamento Final (`.exe` + `data.pak`)

> Índice: [Metas](README.md) | Status: [08_META_STATUS](08_META_STATUS.md) | Docs: [Empacotamento & VFS](../docs/PACKAGING_AND_VFS.md)

## Objetivo
Unificar todo o fluxo do `ps4recomp` para que, a partir de um `.pkg` ou pasta extraída com `eboot.bin` e *assets*, seja gerada diretamente a pasta final distribuível contendo apenas `<NomeDoJogo>.exe` e `data.pak` criptografado (AEAD 256-bit) com montagem automática no VFS.

## Escopo Planejado
- Integração direta entre `CppEmitter`, `PakWriter` e `VfsDevice::mount_pak` com a chave derivada da build.
- Flag `--build-exe` na CLI `ps4recomp` para invocar o CMake/compilador automaticamente e produzir o `.exe` final enxuto ao lado de `data.pak`.
- Teste ponta a ponta compilando um projeto recompilado real + `data.pak` e executando-o nativamente para validar retorno e leitura via VFS.
