# Meta 05 — Info: Empacotamento Compactado & VFS Nativo

> Índice: [Metas](README.md) | Status: [05_META_STATUS](05_META_STATUS.md) | Docs: [Empacotamento & VFS](../docs/PACKAGING_AND_VFS.md)

## Objetivo
Permitir que o projeto recompilado seja distribuído em uma pasta enxuta contendo `<NomeDoJogo>.exe` e containers de dados compactados/protegidos que apenas o próprio executável consegue ler em tempo real via VFS (*Virtual File System*).

## Escopo Planejado
- Formato de container compactado (`.pak`) com índice de arquivos, compressão (LZ4/Zstd ou zlib) e chave/ofuscação vinculada ao executável.
- Ferramenta/flag no `ps4recomp` para empacotar os assets extraídos do `.pkg` direto para `data.pak` na pasta de saída.
- VFS integrado ao `orbis_runtime` interceptando `/app0/...` para leitura e descompressão sob demanda (*streaming*) sem extrair arquivos no disco.
- Testes automatizados de empacotamento, proteção e leitura via VFS.
