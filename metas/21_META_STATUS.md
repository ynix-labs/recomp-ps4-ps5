# Meta 21 — Status: Descompactação Deflate/Zlib Nativa para Segmentos SELF

> Info: [21_META_INFO](21_META_INFO.md)

## Estado: Pendente (0%)

### Próximos Passos
- [ ] Implementar decodificador Inflate/Zlib nativo em C++20.
- [ ] Integrar ao `BinaryLoader` para segmentos `SelfEntry::is_compressed()`.
- [ ] Validar com testes no `ctest`.
