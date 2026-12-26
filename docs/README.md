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

A [Meta 260](../metas/260_META_INFO.md) concluiu a entrada de EKPFS externa. A [Meta 261](../metas/261_META_INFO.md) registra a extração do PFS real do Limbo. A [Meta 278](../metas/278_META_INFO.md) adicionou `--seed` ao CLI e eliminou o alvo sem registro `0x192D00`. As Metas 279 e 280 localizaram e corrigiram o alvo Vtable inválido causado por `MOV CL, DL` não decodificado. As Metas 281 e 282 corrigiram OR de memória e flags de ADD imediato. A Meta 283 corrigiu `SF` para `TEST r32, r32`. As Metas 284 e 285 removeram alvos indiretos pendentes e corrigiram `OR EAX, imm32`. As Metas 286–296 corrigiram `SUB EAX, ESI`, atenderam imports pthread e implementaram criação/alteração de event flags. As Metas 297–298 removeram falhas em `0x1a968c` e `0x510dc8`. A Meta 299 removeu a leitura inválida em `0x3bfc0`; a Meta 300 zerou destinos indiretos sem registro e removeu a leitura inválida em `0x1a62fd`. A [Meta 301](../metas/301_META_INFO.md) rastreou a leitura inválida em `0x1bb133` até um recurso ausente. A [Meta 302](../metas/302_META_INFO.md) corrigiu o alinhamento do índice de `limbo_boot.pkgps4`; o payload de `White.gnf` ainda não foi identificado como GNF e a falha persiste. O progresso está em [Progresso do Limbo](PROGRESS.md).
