# Status — Meta 84

## Estado: Pendente

## Checklist
- [ ] Criar `CompressionCodec` em `include/vfs/enums/compression_codec.hpp`.
- [ ] Implementar `ICodecDecompressor` e `DecompressionManager` em `include/vfs/decompression_manager.hpp` / `src/vfs/decompression_manager.cpp`.
- [ ] Integrar ao `VfsDevice` sem quebrar leitura existente.
- [ ] Adicionar testes no `test_vfs_pak.cpp` e validar via `ctest`.
- [ ] Atualizar documentação em `docs/`.
