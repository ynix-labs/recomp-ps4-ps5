# Meta 06 — Info: Parser PFS Nativo & Extração Direta de `.pkg` Reais

> Índice: [Metas](README.md) | Status: [06_META_STATUS](06_META_STATUS.md) | Docs: [Formato PKG & SFO](../docs/PKG_AND_SFO.md)

## Objetivo
Implementar o leitor do sistema de arquivos **PFS (*PlayStation File System*)** embutido no corpo de arquivos `.pkg` reais do PS4, permitindo listar e extrair `eboot.bin` e os *assets* do jogo diretamente para o pipeline de recompilação e empacotamento `.pak` criptografado.

## Escopo Planejado
- Parser de superbloco e inodes **PFS** dentro do módulo `pkg` (`ps4::pkg::PfsImage`).
- Leitura genérica de diretório raiz (`/`, `eboot.bin`, `sce_module/`, `data/`) sem qualquer hardcode por jogo.
- Integração com `--pkg-recomp` para extrair `eboot.bin` do PFS interno e empacotar os assets diretamente em `data.pak` criptografado.
- Testes automatizados com imagem PFS sintética validando listagem e leitura de arquivos.
