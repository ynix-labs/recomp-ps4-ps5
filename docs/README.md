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

A [Meta 260](../metas/260_META_INFO.md) concluiu a entrada de EKPFS externa. A [Meta 261](../metas/261_META_INFO.md) registra a extração do PFS real do Limbo. A [Meta 278](../metas/278_META_INFO.md) adicionou `--seed` ao CLI. As Metas 279–301 corrigiram caminhos do lifter, imports HLE, destinos indiretos e falhas do bootstrap. A [Meta 302](../metas/302_META_INFO.md) corrigiu a base de offsets do pacote interno e confirmou o GNF real de `White.gnf`. A Meta 303 implementou `ADD AL, imm8`; as Metas 304–305 adicionaram seeds virtuais.

A [Meta 306](../metas/306_META_INFO.md) corrigiu a colisão da TLS com cópia de memória. A [Meta 307](../metas/307_META_INFO.md) rastreou a leitura inválida em `0x1bb133`, e a Meta 310 corrigiu flags ausentes em `ADD reg, reg`. A [Meta 309](../metas/309_META_INFO.md) corrigiu o `trace limbo` em caminhos com espaços.

As Metas 311–347 preservaram seeds validadas; a Meta 348 localizou a reentrada: `sub_289d0` grava `0x516e28` só depois de `sub_46d60`, mas o construtor volta a `sub_31880` na mesma thread antes da gravação. A Meta 349 corrigiu o aborto do host ao destruir threads guest ainda joinable. A Meta 350 testou a publicação antecipada isolada de `0x516e28`: ela ultrapassa `0x318c5`, mas GDB encontra `sub_2afe0` com `RDI=0` no caminho do global separado `0x515260`. O experimento foi removido; a build canônica recompilada volta a falhar em `0x318c5`. O Limbo alcança `sceVideoOutOpen` e `sceVideoOutAddFlipEvent` no caminho canônico, mas ainda não mostrou primeiro frame. A cobertura SELF registrada é 609.291/611.745 instruções (99,5989%), com 148/547 NIDs resolvidos. Seeds dinâmicas `0x47d50` e `0x47a40` estão no manifesto. O aviso de shader (624 bytes versus programa de 8720 bytes) segue presente. O estado detalhado está em [Progresso do Limbo](PROGRESS.md), [Meta 348](../metas/348_META_STATUS.md), [Meta 349](../metas/349_META_STATUS.md) e [Meta 350](../metas/350_META_STATUS.md).
