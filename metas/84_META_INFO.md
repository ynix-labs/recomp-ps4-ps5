# Meta 84 — Camada de Descompressão/I/O Plugável (`Kraken`/`Oodle`)

## Objetivo
Criar uma camada desacoplada e plugável de descompressão de assets e streaming de I/O (`IDecompressor` / `DecompressionManager`) integrada ao `VfsDevice`, suportando registro de codecs (`Zlib`, `Raw`, `OodleKraken` plugável) para evitar gargalos quando jogos de PS4/PS5 fizerem streaming de assets comprimidos em tempo real.

## Escopo
1. **Enum `CompressionCodec` (`include/vfs/enums/compression_codec.hpp`)**:
   - `None`, `Zlib`, `Lz4`, `OodleKraken`.
2. **Interface & Gerenciador (`include/vfs/decompression_manager.hpp` / `src/vfs/decompression_manager.cpp`)**:
   - Interface `ICodecDecompressor` e `DecompressionManager` singleton/instanciável permitindo registrar decodificadores nativos ou plugins externos sem acoplar ao `VfsDevice`.
   - Implementação nativa padrão para `None` (passthrough) e `Zlib` (via `zlib_inflate`), além de detecção de magic header (`0x8C 0x06` / `0xCC 0x06` Kraken) com fallback/erro claro quando plugin externo não estiver registrado.
3. **Integração no `VfsDevice` (`include/runtime/vfs_device.hpp` / `src/runtime/vfs_device.cpp`)**:
   - Expor leitura descomprimida opcional via `DecompressionManager`.
4. **Testes (`tests/test_vfs_pak.cpp`)**:
   - Validar registro de codec customizado (simulando Kraken), passthrough e descompressão via `ctest`.
