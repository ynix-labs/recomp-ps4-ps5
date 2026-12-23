# Meta 01 — Info: Fundação Modular, PKG/SFO & Loader ELF64

> Índice: [Metas](README.md) | Status: [01_META_STATUS](01_META_STATUS.md) | Docs: [Arquitetura](../docs/ARCHITECTURE.md) • [PKG & SFO](../docs/PKG_AND_SFO.md)

## Objetivo
Estabelecer a arquitetura modular em C++20 (sem prefixos acoplados ao nome do projeto), o sistema de build CMake e os módulos de entrada para leitura nativa de pacotes `.pkg` (CNT), `param.sfo` e binários `ELF64` / `SELF` do PS4.

## Escopo Planejado
- Estrutura de pastas modular (`pkg`, `loader`, `lifter`, `emitter`, `runtime`, `cli`, `tests`).
- Parser e extrator nativo de `.pkg` (`PkgArchive`) com suporte a tabela de nomes (`0x0200`).
- Parser de metadados `param.sfo` (`SfoDocument`).
- Carregador `ELF64` / detector `PS4 SELF` (`BinaryLoader`) e mapeador inicial de NIDs (`NidResolver`).
- Suíte de testes automatizados (`test_pkg` e `test_recomp`).
