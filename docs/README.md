# Documentação — Ynix Recomp PS4 & PS5

Índice central da documentação do **Ynix Recomp PS4 & PS5**. O foco ativo é executar *Limbo* (`CUSA01664`) no PC, desde a extração do PKG até o primeiro frame e a validação de vídeo, áudio e controles; o estado atual está em [Progresso do Limbo](PROGRESS.md).

[Ferramentas de diagnóstico](../tools/README.md) para triagem e validação rápida dos ELF.

## Documentos Técnicos (`docs/`)

| Documento | Descrição |
| :--- | :--- |
| [Arquitetura Modular](ARCHITECTURE.md) | Visão geral dos módulos (`pkg`, `loader`, `lifter`, `emitter`, `runtime`, `cli`) e fluxo de dados |
| [Formato PKG & SFO](PKG_AND_SFO.md) | Especificação nativa de pacotes PS4 `.pkg` (CNT), tabela de entradas e `param.sfo` |
| [Lifter x86-64 & Emissor C++](LIFTER_AND_EMITTER.md) | Decodificação System V AMD64, descoberta multi-função e geração de C++20 |
| [Runtime Orbis OS HLE](ORBIS_RUNTIME.md) | `CpuContext`, `MemorySpace`, threading, logs/telemetria e stubs HLE |
| [GPU, PM4 & Shaders SPIR-V](GPU_AND_SHADERS.md) | `Pm4Parser`, `VideoOutDevice`, `GcnShaderDecoder` e `SpirvEmitter` |
| [Empacotamento & VFS Nativo](PACKAGING_AND_VFS.md) | Estrutura `<Jogo>.exe` + `data.pak` compactado/protegido lido via VFS |
| [Smoke Test Cross-Gen](CROSSGEN_SMOKE_TEST.md) | Auditoria comparativa de *Vampire Survivors* (PS4 vs. PS5) |
| [Referências Técnicas Salvas](references/README.md) | Repositório local de documentações externas, specs e tabelas úteis |

## Metas do Projeto

O catálogo de metas tem uma única fonte em [metas/README.md](../metas/README.md), com os links INFO/STATUS e o estado atual de cada meta.

A [Meta 260](../metas/260_META_INFO.md) concluiu a entrada de EKPFS externa. A [Meta 261](../metas/261_META_INFO.md) registra a extração do PFS real do Limbo. A [Meta 278](../metas/278_META_INFO.md) adicionou `--seed` ao CLI e eliminou o alvo sem registro `0x192D00`. A [Meta 279](../metas/279_META_INFO.md) localizou os alvos Vtable inválidos em `0x192D26`; a [Meta 280](../metas/280_META_INFO.md) corrigiu o desalinhamento por `MOV CL, DL` não decodificado em `0x19928C`. A [Meta 281](../metas/281_META_INFO.md) implementou OR de memória usado pelo alocador; a [Meta 282](../metas/282_META_INFO.md) corrigiu flags de ADD imediato e foi validada em build e runtime. O processo segue sem janela; a [Meta 283](../metas/283_META_INFO.md) investiga a busca da árvore em `sub_2ed090`, que não reconhece o nó sentinela no campo `+0x19`. O progresso está em [Progresso do Limbo](PROGRESS.md).
