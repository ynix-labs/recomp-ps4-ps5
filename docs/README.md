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

As Metas 311–347 preservaram seeds validadas; a Meta 348 localizou a reentrada em `0x318c5`. As Metas 351–370 corrigiram exports, destinos indiretos, instruções e HLEs de inicialização. A Meta 371 resolveu `sceKernelDebugRaiseExceptionOnReleaseMode`; a Meta 372 registrou `0x5BE6A0`; e a Meta 373 resolveu `sceKernelDebugRaiseException`, permitindo ao runtime seguir. A Meta 374 adicionou `SETcc` com destino em memória e corrigiu a leitura inválida em `0x5D614C`. CTest passou 6/6, a build canônica terminou com código 0 e a cobertura atual é 99,6024% (609.272/611.704 instruções), com 149/547 NIDs resolvidos. O Limbo ainda não mostra frame: GDB rastreou agora uma escrita inválida em `sub_199180`, Meta 375. Veja [Progresso do Limbo](PROGRESS.md) e o [índice de metas](../metas/README.md).
