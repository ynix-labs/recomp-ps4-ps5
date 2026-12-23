# Meta 09 — Info: Parser Completo de SELF & Segmentos Comerciais do PS4

> Índice: [Metas](README.md) | Status: [09_META_STATUS](09_META_STATUS.md) | Docs: [Arquitetura](../docs/ARCHITECTURE.md)

## Objetivo
Expandir o `BinaryLoader` para ler a tabela de entradas de segmentos do cabeçalho **PS4 SELF** (`SelfEntry`), reconstruir segmentos `ELF64` de *dumps* descriptografados do console (incluindo blocos comprimidos zlib/deflate) e preparar o pipeline para binários comerciais reais.

## Escopo Planejado
- Estruturas `SelfEntry` em `include/loader/types/self_entry.hpp` seguindo o padrão `types/`.
- Leitura completa de `SelfHeader::num_entries` e reconstrução de segmentos ELF64 no `BinaryLoader`.
- Suporte a blocos SELF comprimidos e validação com SELF sintético multi-segmento no `recomp_tests`.
