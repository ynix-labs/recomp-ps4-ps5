# Meta 21 — Info: Descompactação Deflate/Zlib Nativa para Segmentos SELF

> Índice: [Metas](README.md) | Status: [21_META_STATUS](21_META_STATUS.md) | Docs: [Arquitetura](../docs/ARCHITECTURE.md)

## Objetivo
Implementar um descompactador **Deflate (RFC 1951)** / **Zlib (RFC 1950)** nativo em C++20 (sem dependências externas) para permitir que o `BinaryLoader` descompacte segmentos de arquivos `PS4 SELF` marcados com `SelfEntry::is_compressed()`.

## Escopo Planejado
- Módulo/utilitário de descompactação Inflate (blocos não comprimidos, Huffman fixo e dinâmico) em `include/loader/` e `src/loader/`.
- Integração com `BinaryLoader::load_from_bytes` quando `se.is_compressed()` for verdadeiro.
- Testes automatizados no `recomp_tests` validando descompactação de fluxo Zlib/Deflate e SELF comprimido.
